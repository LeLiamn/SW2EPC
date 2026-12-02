"""Build a progress report in the decompilati.onl format (https://decompilati.onl/docs/report-format).

The report only contains numbers (byte counts) and format names: no game data. It needs your own
disc image, so it is generated locally and committed as progress/report.json.

What is measured:
- code: the boot executable named in SYSTEM.CNF. "total" is its code size (the .text section
  if it has one, else an estimate up to the last `jr $ra`). "non_matching" = the original size of the
  functions decompiled in src/ (each tagged '/* 0xADDRESS, SIZE bytes'); "matching" = those whose
  tag goes on with ', matching' (proven byte-identical with the original compiler on decomp.me, the
  scratch link follows the tag).
- functions: the number of functions (those found by Ghidra's analysis, kept locally, plus decompiled
  ones it missed) and how many of them match.
- data: every file on the disc except the executable, SYSTEM.CNF and IOP modules. LINKDATA
  containers and the packs inside them are opened (see tools/pack.py) and their leaves grouped by
  real format (signature); the container structure itself (tables, padding) counts as "Containers". Other files are grouped
  by extension. A format counts as "done" when it is fully documented in docs/formats and readable
  by the tools. Statuses live in FORMAT_STATUS below.

Usage:
  py tools/progress.py image.iso            write progress/report.json
  py tools/progress.py image.iso --stdout   print it instead
"""
import json
import struct
import re
import os
import sys
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elf_info  # noqa: E402
from disc_info import system_cnf  # noqa: E402
from iso_list import SECTOR, list_image, read_file  # noqa: E402
import linkdata  # noqa: E402
import pack  # noqa: E402
import battlefield  # noqa: E402
import efb  # noqa: E402
import ipu  # noqa: E402
import soundbank  # noqa: E402
import ps2icon  # noqa: E402
import text  # noqa: E402
import lz  # noqa: E402
import tim2  # noqa: E402
import pac0  # noqa: E402
import ps2model  # noqa: E402
import motion  # noqa: E402
import event  # noqa: E402

# Format -> ("done" | "todo", description). Keep in sync with docs/formats/README.md.
FORMAT_STATUS = {
    "Containers": ("done", "LINKDATA and pack tables (3 pack variants), padding"),
    "TIM2": ("done", "Textures (Sony TIM2), convertible to PNG"),
    "MPEG2": ("done", "Movies (Sony PSS: MPEG-2 + ADPCM + AC-3), exportable to MKV"),
    "ANS stream": ("done", "Music streams (SPU ADPCM), decodable to WAV"),
    "PS2": ("done", "3D models with skeleton and skinning, exportable to OBJ"),
    "Motion": ("done", "Animations (keyframed cubic curves per node and component)"),
    "Motion (atypical)": ("todo", "Motions with an unknown track type"),
    "ADPCM sounds": ("done", "Sound-effect bank and other raw SPU ADPCM files, decodable to WAV"),
    "Sound bank headers": ("done", "Sony HD sound bank headers (IECS chunks) for the ADPCM banks"),
    "LZ archive": ("done", "LZ-compressed LINKDATA containers (title screen textures)"),
    "Game state tables": ("done", "Fixed-size tables copied whole into the game state (Empire starts, event predata, 1309)"),
    "Sound tables": ("done", "SeManager.c's table of sound streams (position and size in sectors)"),
    "Text": ("done", "Text tables (messages, event dialogues): offsets and NUL-terminated strings"),
    "Save icon": ("done", "PS2 memory-card 3D icon (vertices, animation, 128x128 texture)"),
    "Event motions": ("done", "Motions embedded in the in-engine cutscene (event) files"),
    "Event commands": ("done", "Typed command records of the event files and scenario scripts (+ padding)"),
    "Event commands (unparsed)": ("todo", "Event command records that do not parse"),
    "PS2 variant": ("todo", "'PS2 ' files without nodes (different layout)"),
    "tm3": ("done", "Textures as GS upload packets (8-bit + palettes), convertible to PNG"),
    "TMD2": ("done", "Static scene objects (geometry, UVs, colours, normals), exportable to OBJ"),
    "IPU": ("done", "IPU movies (ipu2: frame table + PS2 IPU frames), convertible to video"),
    "IPU (unparsed)": ("todo", "ipu2 files that do not parse"),
    "PAC0": ("done", "PAC0 files: per-voice data in three sections of 3-byte entries (ev_main.c)"),
    "PAC0 (unparsed)": ("todo", "PAC0 files that do not parse"),
    "EFB": ("done", "Visual effects: sprite and emitter layers, parameters mapped from effect.c"),
    "EFB (unparsed)": ("todo", "EFB files that do not parse"),
    "Battlefield": ("done", "Battlefields: terrain (height grid, layers, tiles) and second pack (nodes, objects, ranges)"),
    "Unidentified": ("todo", "Leaves without a known signature (models, motions, scripts...)"),
}

SRC_DIR = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "src")
FUNCTION_TAG = re.compile(r"/\* 0x([0-9A-Fa-f]{8}), (0x[0-9A-Fa-f]+|\d+) bytes(, matching)?")


# The executable's code segment, set by build_report: (bytes, start address). With it, the alignment
# padding after a function (zero words, the MIPS nop, up to the next 16-byte boundary) counts
# with that function: it is not code, and no tag can cover it otherwise.
TEXT = None


def padding_after(end):
    """Bytes of nop padding from `end` to the next 16-byte boundary, or to the next 8-byte one
    (the Sony libraries align their functions to 8): 0 if not all nops."""
    if TEXT is None:
        return 0
    data, base = TEXT
    off = end - base
    for align in (16, 8):
        pad = (-end) % align
        if pad and 0 <= off and off + pad <= len(data) and data[off:off + pad] == bytes(pad):
            return pad
    return 0


def decompiled_functions():
    """{address: (size, matching)} of the functions decompiled in src/, each tagged
    '/* 0xADDRESS, SIZE bytes' (', matching' after it when proven on decomp.me). The size
    includes the function's alignment padding when the executable is known."""
    seen = {}
    for root, _, files in os.walk(SRC_DIR):
        for name in files:
            if name.endswith((".c", ".h")):
                text = open(os.path.join(root, name), encoding="utf-8").read()
                for addr, size, matching in FUNCTION_TAG.findall(text):
                    a, s = int(addr, 16), int(size, 0)
                    seen[a] = (s + padding_after(a + s), bool(matching))
    if TEXT is not None:
        # Wider alignment (32 or 64 bytes before some blocks): nop bytes up to the next tagged
        # function belong to the function before them, and leading nops to the first one.
        data, base = TEXT
        starts = sorted(seen)
        for k, a in enumerate(starts):
            s, m = seen[a]
            end = a + s
            nxt = starts[k + 1] if k + 1 < len(starts) else base + len(data)
            if end > nxt:                        # padding counted past the next object
                seen[a] = (nxt - a, m)
                end = nxt
            if end < nxt and data[end - base:nxt - base] == bytes(nxt - end):
                seen[a] = (nxt - a, m)
        if starts and starts[0] > base and data[:starts[0] - base] == bytes(starts[0] - base):
            s, m = seen[starts[0]]
            seen[starts[0]] = (s + starts[0] - base, m)
    return seen


GHIDRA_LIST = os.path.join(os.path.dirname(SRC_DIR), "ghidra_project", "out_r5900", "all.c")


def function_counts():
    """{"total", "matching"}: functions found by Ghidra's analysis (local file, if present) plus
    the decompiled ones it missed, and how many of them match."""
    seen = decompiled_functions()
    addrs = set(seen)
    if os.path.exists(GHIDRA_LIST):
        text = open(GHIDRA_LIST, encoding="utf-8", errors="replace").read()
        addrs |= {int(a, 16) for a in re.findall(r"// ==== \S+ at 0x([0-9a-f]{8}), \d+ bytes", text)}
    return {"total": len(addrs), "matching": sum(1 for s, m in seen.values() if m)}


def decompiled_code():
    """Bytes of original code covered by src/: matching (proven on decomp.me) and non-matching
    (equivalent C, not verified by compiling)."""
    return split(decompiled_functions().values()), len(decompiled_functions())


def split(functions):
    """{"matching": bytes, "non_matching": bytes} of (size, matching) pairs."""
    functions = list(functions)
    return {"matching": sum(s for s, m in functions if m),
            "non_matching": sum(s for s, m in functions if not m)}


CODE_MAP = os.path.join(os.path.dirname(SRC_DIR), "progress", "code_map.json")


def code_areas(start, end):
    """Split the code into areas by original source file, grouped by theme.

    Each source file is placed by the functions that reference its name (progress/code_map.json);
    a file's estimated range runs from halfway after the previous file's anchors to halfway before
    the next one's. These ranges are estimates until the files' real boundaries are known."""
    cmap = json.load(open(CODE_MAP, encoding="utf-8"))
    anchors = sorted((int(a, 16), name) for name, addrs in cmap["anchors"].items() for a in addrs)
    runs = []                                    # consecutive anchors of the same file
    for addr, name in anchors:
        if runs and runs[-1][0] == name:
            runs[-1][2] = addr
        else:
            runs.append([name, addr, addr])
    ranges = defaultdict(list)
    first = runs[0][1]
    ranges["(start-up and main loop)"].append((start, first))
    for i, (name, lo, hi) in enumerate(runs):
        a = first if i == 0 else (runs[i - 1][2] + lo) // 2
        b = end if i == len(runs) - 1 else (hi + runs[i + 1][1]) // 2
        ranges[name].append((a, b))
    done = decompiled_functions()

    def leaf(name):
        spans = ranges[name]
        mine = {f: s for f, s in done.items() if any(a <= f < b for a, b in spans)}
        # The range is an estimate: never report less code than the functions found in it.
        total = max(sum(b - a for a, b in spans), sum(s for s, m in mine.values()))
        where = ", ".join(f"0x{a:06X}-0x{b:06X}" for a, b in spans)
        return {"name": name, "description": f"Estimated range {where}; {len(mine)} function(s) decompiled",
                "code": {"total": total, **split(mine.values())},
                "decompiled_functions": {"count": len(mine), "matching": sum(1 for s, m in mine.values() if m)}}

    areas = [leaf("(start-up and main loop)")]
    areas[0]["description"] = "Runtime start-up, scene manager and main loop. " + areas[0]["description"]
    for theme, files in cmap["themes"].items():
        children = [leaf(f) for f in files if f in ranges]
        if children:
            areas.append({"name": theme, "children": children})
    return areas

SKIP_EXTENSIONS = {"IRX", "IMG", "CNF"}
CONTAINER_KIND = {"ANS": "ANS stream", "CNS": "MPEG2"}
LEAF_KIND = {"tm2": "TIM2", "tm3": "tm3", "tmd2": "TMD2", "ps2": "PS2", "pac": "PAC0",
             "ipu": "IPU", "pss": "MPEG2", "efb": "EFB", "bin": "Unidentified"}


def is_raw_adpcm(leaf):
    """Raw SPU ADPCM: starts with a silent frame and every frame looks like ADPCM."""
    if len(leaf) < 64 or len(leaf) % 16 or any(leaf[:16]):
        return False
    frames = range(16, len(leaf), 16)
    good = sum(1 for i in frames if (leaf[i] >> 4) <= 4 and (leaf[i] & 15) <= 12
               and leaf[i + 1] in (0, 1, 2, 3, 4, 6, 7))
    return good >= 0.99 * len(frames)


def motion_parses(leaf):
    try:
        tail = leaf[motion.parse(leaf)["end"]:]
    except (motion.MotionError, ValueError, Exception):
        return False
    if not tail or (len(tail) < 16 and not any(tail)):
        return True
    # A few motions end with extra track headers that carry no data ((header >> 13) & 7 == 0, the
    # number of floats per key the game's reader uses, func_00167730).
    return len(tail) % 4 == 0 and all((h >> 13) & 7 == 0
                                      for h in struct.unpack_from(f"<{len(tail) // 4}I", tail))


def lz_archive(leaf):
    """An LZ-compressed LINKDATA container whose leaves all have known formats (SceneTitle.c)."""
    try:
        lz.header(leaf)
        out = lz.decompress(leaf)
    except lz.LzError:
        return False
    return out[:4] == pack.LINKDATA_SIG and all(
        LEAF_KIND[pack.kind_of(x)] != "Unidentified" for _, x in pack.iter_leaves(out))


def known_entries(data):
    """{entry name: format} of whole LINKDATA entries recognised by their structure (their leaves
    carry no signature of their own)."""
    known = {}
    for e in linkdata.parse_header(data)["entries"]:
        if e["index"] == 61:                    # memory-card icon (saveload.c)
            try:
                ps2icon.parse(data[e["offset"]:e["offset"] + e["size"]])
                known["0061"] = "Save icon"
            except (ps2icon.IconError, struct.error):
                pass
        size = e["size"]
        if 160 <= e["index"] <= 170 and size == 500 + 3000 + 0xFCE4:
            known[f"{e['index']:04d}"] = "Game state tables"   # emp_cq_main.c, func_0030CD80
        if e["index"] == 171 and size % 0x3C == 0:
            known["0171"] = "Game state tables"                 # emp_ev_predata.c, 0x3C-byte records
        if e["index"] == 1309 and size % 0x140 == 0:
            known["1309"] = "Game state tables"                 # SecretSorts.c, 0x140-byte records
        if e["index"] == 1385 and size >= 8:    # SeManager.c: stream table, 20-byte records
            if 8 + 20 * struct.unpack_from("<I", data, e["offset"])[0] == size:
                known["1385"] = "Sound tables"
        if 1282 <= e["index"] <= 1308:          # MiniMap.c (entry from a table at 0x0040D630)
            mm = data[e["offset"]:e["offset"] + e["size"]]
            offs = pack.is_pack(mm)
            if offs is not None and len(offs) == 2 and offs[1] - offs[0] == 1024 and                     mm[offs[1]:offs[1] + 4] == b"TIM2":
                known[f"{e['index']:04d}"] = "TIM2"           # 32 x 32 zone grid + the map image
        raw = data[e["offset"]:e["offset"] + e["size"]]
        n0 = struct.unpack_from("<I", raw, 0)[0] if size >= 4 else 0
        n4 = struct.unpack_from("<I", raw, 4)[0] if size >= 8 else 0
        tables = {                              # entry: record layout checked against the reader
            51: size == 4 + 0x2C * n0,           # sc_ubase.c: count + 0x2C-byte records
            53: size == 4 + 100 * n0,            # sc_ctrl.c: the battlefield table (0x005BA694)
            1386: size % 0xA0 == 0,              # ModelManager.c: 0xA0-byte records
            1387: size % 0x20 == 0,              # Weapon.c: 0x20-byte records
            1388: size % 0x30 == 0,              # Weapon.c: 0x30-byte records
            1390: size == 0x10 + 0x48 * n4,      # Bullet.c: header + 0x48-byte records
            1310: size % 0x30 == 0,              # SecretSorts.c
            1195: size % 0x78 == 0,              # emp_FldBase.c: 20 x 6 bytes per scenario
        }
        if tables.get(e["index"]):
            known[f"{e['index']:04d}"] = "Game state tables"
        if (e["index"] in (52, 62, 1194, 3079) and pack.is_pack(raw) is not None) or                 (e["index"] == 63 and n0 == 0x1F):
            # Stage.c, RelayCamera.c, ObjAction.c (31 parts for handlers at 0x0043FE40),
            # emp_war_fix.c, SecretsScene.c: packs whose parts the reader relocates and uses
            known[f"{e['index']:04d}"] = "Game state tables"
        if e["index"] == 172:                   # event dialogues (emp_ev_still.c)
            try:
                event.check_dialogues(data[e["offset"]:e["offset"] + e["size"]])
                known["0172"] = "Text"
            except (event.EventError, struct.error):
                pass
        if 2859 <= e["index"] <= 3044:         # field data of each battlefield (Field.c)
            try:
                battlefield.parse_field(data[e["offset"]:e["offset"] + e["size"]])
                known[f"{e['index']:04d}"] = "Battlefield"
            except (battlefield.BattlefieldError, struct.error):
                pass
        if 3045 <= e["index"] <= 3078 and size == 576:   # lighting (StgAmbient.c): 36 vec4 floats
            vals = struct.unpack_from("<144f", data, e["offset"])
            if all(v == v and abs(v) < 1e7 for v in vals):
                known[f"{e['index']:04d}"] = "Battlefield"
        if 2486 <= e["index"] < 2672:          # second pack of each battlefield (Stage.c)
            try:
                battlefield.parse_pack2(data[e["offset"]:e["offset"] + e["size"]])
                known[f"{e['index']:04d}"] = "Battlefield"
            except (battlefield.BattlefieldError, struct.error):
                pass
    return known


LEFT = None      # set to a list to collect the leaves still not understood (path, size, kind, head)


def count_container(data, sizes, forced_kind=None):
    """Add a LINKDATA container's bytes to `sizes`, by leaf format (opening nested packs)."""
    used = 0
    if forced_kind:
        for e in linkdata.parse_header(data)["entries"]:
            sizes[forced_kind] += e["size"]
            used += e["size"]
    else:
        known = known_entries(data)
        for path, leaf in pack.iter_leaves(data):
            kind = LEAF_KIND[pack.kind_of(leaf)]
            entry = path.split(".")[0]
            if kind == "Unidentified" and entry in known:
                kind = known[entry]
            if kind == "PAC0" and pac0.parse(leaf) is None:
                kind = "PAC0 (unparsed)"
            if kind == "IPU":
                try:
                    ipu.parse(leaf)
                except ipu.IpuError:
                    kind = "IPU (unparsed)"
            if kind == "EFB":
                try:
                    efb.parse(leaf)
                except efb.EfbError:
                    kind = "EFB (unparsed)"
            if kind == "PS2" and leaf[0x10:0x12] == bytes(2):
                kind = "PS2" if ps2model.check_variant(leaf) else "PS2 variant"
            elif kind == "Unidentified" and leaf[:4] == bytes((0x51, 0, 0, 0)):
                kind = "Motion" if motion_parses(leaf) else "Motion (atypical)"
            elif kind == "Unidentified" and leaf[:4] == battlefield.MAGIC:
                try:
                    battlefield.parse(leaf)
                    kind = "Battlefield"
                except battlefield.BattlefieldError:
                    pass
            elif kind == "Unidentified" and leaf[:8] == soundbank.HD_MAGIC:
                try:
                    soundbank.parse_headers(leaf)
                    kind = "Sound bank headers"
                except ValueError:
                    pass
            elif kind == "Unidentified" and tim2.is_clt2(leaf):
                kind = "TIM2"                       # palette-only TIM2 (CLT2)
            elif kind == "Unidentified" and event.check_emp_sc(leaf):
                kind = "Event commands"             # Empire scenario tables (emp_sc.c)
            elif kind == "Unidentified" and pac0.parse_wrapped(leaf) is not None:
                kind = "PAC0"
            elif kind == "Unidentified" and text.telop(leaf) is not None:
                kind = "Text"
            elif kind == "Unidentified" and motion.check_action_table(leaf):
                kind = "Motion"                     # action table of a motion pack
            elif kind == "Unidentified" and lz_archive(leaf):
                kind = "LZ archive"
            elif kind == "Unidentified" and (text.strings(leaf) is not None
                                             or text.record_tables(leaf) is not None
                                             or text.pair_tables(leaf) is not None
                                             or text.plain(leaf)):
                kind = "Text"
            elif kind == "Unidentified" and (leaf == b"X" * len(leaf) or not any(leaf)):
                kind = "Containers"                 # filler entries of a pack ("XXXX...", zeros)
            elif kind == "Unidentified" and is_raw_adpcm(leaf):
                kind = "ADPCM sounds"
            elif kind == "Unidentified" and (event.is_event(leaf) or event.is_old_script(leaf)):
                try:
                    if event.is_event(leaf):
                        event.check_commands(leaf)
                        _, end = event.commands(leaf)
                    else:
                        _, end = event.old_script(leaf)
                    played = sum(m["end"] for _, _, m in event.motions(leaf, end))
                    script = "Event commands"
                except (event.EventError, ValueError, struct.error):
                    played, script = 0, "Event commands (unparsed)"
                sizes["Event motions"] += played
                sizes[script] += len(leaf) - played
                used += len(leaf)
                continue
            sizes[kind] += len(leaf)
            used += len(leaf)
            if LEFT is not None and FORMAT_STATUS.get(kind, ("todo",))[0] == "todo":
                LEFT.append((path, len(leaf), kind, leaf[:8].hex()))
    sizes["Containers"] += len(data) - used


def code_total(elf):
    text = next((s for s in elf["sections"] if s["name"] == ".text"), None)
    if text:
        return text["size"]
    start, end, _ = elf_info.estimate_code(elf)
    return end - start


def build_report(image):
    _, exe = system_cnf(image)
    elf = elf_info.parse(read_file(image, exe))
    total = code_total(elf)
    global TEXT
    seg = next((s for s in elf["segments"] if s["type"] == 1 and s["filesz"]), None)
    if seg:                                      # (the sections have no names: use the segment)
        TEXT = (elf["data"][seg["offset"]:seg["offset"] + min(seg["filesz"], total)], seg["vaddr"])

    sizes = defaultdict(int)
    disc = open(image, "rb")
    for name, lba, size in list_image(image)[2]:
        base = os.path.basename(name)
        ext = base.rsplit(".", 1)[-1].upper() if "." in base else "(none)"
        if base.upper() == exe.upper() or ext in SKIP_EXTENSIONS or "/MODULES/" in name.upper():
            continue
        if base.upper().startswith("LINKDATA."):
            disc.seek(lba * SECTOR)
            count_container(disc.read(size), sizes, CONTAINER_KIND.get(ext))
        else:
            sizes[ext] += size
    disc.close()

    areas = []
    for kind, size in sorted(sizes.items(), key=lambda kv: -kv[1]):
        status, description = FORMAT_STATUS.get(kind, ("todo", "Not studied yet"))
        areas.append({"name": kind, "description": description,
                      "data": {"total": size, "done": size if status == "done" else 0}})

    matched, functions = decompiled_code()
    code = {"total": total, **matched}
    start, _, _ = elf_info.estimate_code(elf)
    return {
        "unit": "bytes",
        "code": code,
        "data": {"total": sum(a["data"]["total"] for a in areas),
                 "done": sum(a["data"]["done"] for a in areas)},
        "functions": function_counts(),
        "layout": "treemap",
        "areas": code_areas(start, start + total) + [
            {"name": "Game data", "description": "Files on the disc, by format (data only)",
             "weight": total // 10, "children": areas},
        ],
    }


def main():
    sys.stdout.reconfigure(encoding="utf-8")
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(1)
    report = build_report(sys.argv[1])
    text = json.dumps(report, indent=2) + "\n"
    if "--stdout" in sys.argv:
        print(text, end="")
        return
    out = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                       "progress", "report.json")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    print(f"Wrote {out}: code {report['code']['matching']}/{report['code']['total']} bytes, "
          f"data {report['data']['done']}/{report['data']['total']} bytes")
    # Our own badges, history and summary (tools/badges.py), independent of decompilati.onl.
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import badges
    badges.main()


if __name__ == "__main__":
    main()
