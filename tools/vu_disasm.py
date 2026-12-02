"""VU micro-mode disassembler for the VU1 microcode stored in the boot executable.

Usage:
  py tools/vu_disasm.py <exe> [--from 0x3F9680] [--to 0x403D30]

The area is walked as a DMA chain (source chain mode, as the EE sends it to VIF1): each 16-byte
DMA tag (u16 QWC, bits 28-30 = ID, u32 address) carries two VIF codes in its upper 8 bytes,
followed by QWC quadwords of VIF stream. The walk stops at a tag that is not 'cnt' (1) or
'ret' (6) with a non-zero QWC; whatever is left of the range is printed as raw data.

VIF codes (u32): bits 0-15 IMMEDIATE, 16-23 NUM, 24-30 CMD, bit 31 = interrupt.
  0x00 NOP, 0x01 STCYCL, 0x02 OFFSET, 0x03 BASE, 0x04 ITOP, 0x05 STMOD, 0x06 MSKPATH3, 0x07 MARK,
  0x10 FLUSHE, 0x11 FLUSH, 0x13 FLUSHA, 0x14 MSCAL, 0x15 MSCALF, 0x17 MSCNT,
  0x20 STMASK (+1 word), 0x30 STROW / 0x31 STCOL (+4 words),
  0x4A MPG (NUM pairs, 0 = 256, loaded at IMMEDIATE*8; the data is 64-bit aligned),
  0x50 DIRECT / 0x51 DIRECTHL (IMMEDIATE quadwords, 0 = 65536), 0x60-0x7F UNPACK.

A micro instruction is a 64-bit pair: the low word is the LOWER instruction, the high word the
UPPER one. Micro addresses below count pairs (byte address / 8).

UPPER word: bit 31 I (the lower word is a float immediate loaded into I: LOI), 30 E (end: the
program stops after the next pair), 29 M (VU0 only), 28 D (debug break), 27 T (debug halt),
bits 21-24 dest (x = 24, y = 23, z = 22, w = 21), ft 16-20, fs 11-15, fd 6-10, opcode 0-5.
Opcodes 0x3C-0x3F use an 11-bit opcode (bits 6-10 << 2 | bits 0-1): ACC / conversion forms.
Broadcast forms take the field in bits 0-1 (x, y, z, w).

LOWER word: bits 25-31 opcode. 0x40 means a register form selected by bits 0-5 (0x3C-0x3F:
11-bit opcode as for the upper word). Fields: dest 21-24, it/ft 16-20, is/fs 11-15, id/fd 6-10,
fsf 21-22, ftf 23-24; imm11 = bits 0-10 (signed), imm5 = bits 6-10 (signed),
imm15 = bits 21-24 << 11 | bits 0-10, imm12 = bit 21 << 11 | bits 0-10, imm24 = bits 0-23.
Branch targets are relative to the pair after the branch: target = addr + 1 + imm11.
"""
import struct
import sys

BC = 'xyzw'
VIF_NAMES = {0x00: 'NOP', 0x01: 'STCYCL', 0x02: 'OFFSET', 0x03: 'BASE', 0x04: 'ITOP',
             0x05: 'STMOD', 0x06: 'MSKPATH3', 0x07: 'MARK', 0x10: 'FLUSHE', 0x11: 'FLUSH',
             0x13: 'FLUSHA', 0x14: 'MSCAL', 0x15: 'MSCALF', 0x17: 'MSCNT', 0x20: 'STMASK',
             0x30: 'STROW', 0x31: 'STCOL', 0x4A: 'MPG', 0x50: 'DIRECT', 0x51: 'DIRECTHL'}


def dest(w):
    return ''.join(c for i, c in enumerate('xyzw') if w >> (24 - i) & 1)


def sx(v, bits):
    return v - (1 << bits) if v >> (bits - 1) & 1 else v


def upper(w):
    d, ft, fs, fd, op = dest(w), w >> 16 & 31, w >> 11 & 31, w >> 6 & 31, w & 63
    r = lambda n: 'vf%02d' % n
    if op < 0x1C:
        name = ('ADD', 'SUB', 'MADD', 'MSUB', 'MAX', 'MINI', 'MUL')[op >> 2] + BC[op & 3]
        return '%s.%s %s, %s, %s%s' % (name, d, r(fd), r(fs), r(ft), BC[op & 3])
    if op < 0x28:
        name, src = {0x1C: ('MULq', 'Q'), 0x1D: ('MAXi', 'I'), 0x1E: ('MULi', 'I'),
                     0x1F: ('MINIi', 'I'), 0x20: ('ADDq', 'Q'), 0x21: ('MADDq', 'Q'),
                     0x22: ('ADDi', 'I'), 0x23: ('MADDi', 'I'), 0x24: ('SUBq', 'Q'),
                     0x25: ('MSUBq', 'Q'), 0x26: ('SUBi', 'I'), 0x27: ('MSUBi', 'I')}[op]
        return '%s.%s %s, %s, %s' % (name, d, r(fd), r(fs), src)
    if op < 0x30:
        name = ('ADD', 'MADD', 'MUL', 'MAX', 'SUB', 'MSUB', 'OPMSUB', 'MINI')[op - 0x28]
        return '%s.%s %s, %s, %s' % (name, d, r(fd), r(fs), r(ft))
    if op < 0x3C:
        return '?upper %08X' % w
    op = (w >> 6 & 31) << 2 | (w & 3)
    if op < 0x10 or 0x18 <= op < 0x1C:
        name = {0: 'ADDA', 1: 'SUBA', 2: 'MADDA', 3: 'MSUBA', 6: 'MULA'}[op >> 2] + BC[op & 3]
        return '%s.%s ACC, %s, %s%s' % (name, d, r(fs), r(ft), BC[op & 3])
    if op < 0x18:
        name = ('ITOF', 'FTOI')[op >> 2 & 1] + ('0', '4', '12', '15')[op & 3]
        return '%s.%s %s, %s' % (name, d, r(ft), r(fs))
    if op == 0x1D:
        return 'ABS.%s %s, %s' % (d, r(ft), r(fs))
    if op == 0x1F:
        return 'CLIPw.xyz %s, %sw' % (r(fs), r(ft))
    if op == 0x2F:
        return 'NOP' if (w & 0x07FFFFFF) == 0x2FF else 'NOP ?%08X' % w
    acc = {0x1C: ('MULAq', 'Q'), 0x1E: ('MULAi', 'I'), 0x20: ('ADDAq', 'Q'),
           0x21: ('MADDAq', 'Q'), 0x22: ('ADDAi', 'I'), 0x23: ('MADDAi', 'I'),
           0x24: ('SUBAq', 'Q'), 0x25: ('MSUBAq', 'Q'), 0x26: ('SUBAi', 'I'),
           0x27: ('MSUBAi', 'I')}
    if op in acc:
        return '%s.%s ACC, %s, %s' % (acc[op][0], d, r(fs), acc[op][1])
    three = {0x28: 'ADDA', 0x29: 'MADDA', 0x2A: 'MULA', 0x2C: 'SUBA', 0x2D: 'MSUBA',
             0x2E: 'OPMULA'}
    if op in three:
        return '%s.%s ACC, %s, %s' % (three[op], d, r(fs), r(ft))
    return '?upper %08X' % w


def lower(w, addr):
    """Returns (text, branch target or None)."""
    d, t, s, i5 = dest(w), w >> 16 & 31, w >> 11 & 31, w >> 6 & 31
    fsf, ftf = BC[w >> 21 & 3], BC[w >> 23 & 3]
    imm11 = sx(w & 0x7FF, 11)
    vf, vi = (lambda n: 'vf%02d' % n), (lambda n: 'vi%02d' % n)
    op = w >> 25
    if op == 0x40:
        f = w & 63
        if f in (0x30, 0x31, 0x34, 0x35):
            name = {0x30: 'IADD', 0x31: 'ISUB', 0x34: 'IAND', 0x35: 'IOR'}[f]
            return '%s %s, %s, %s' % (name, vi(i5), vi(s), vi(t)), None
        if f == 0x32:
            return 'IADDI %s, %s, %d' % (vi(t), vi(s), sx(i5, 5)), None
        if f < 0x3C:
            return '?lower %08X' % w, None
        f = i5 << 2 | (w & 3)
        if w == 0x8000033C:
            return 'NOP', None
        simple = {
            0x30: 'MOVE.%s %s, %s' % (d, vf(t), vf(s)),
            0x31: 'MR32.%s %s, %s' % (d, vf(t), vf(s)),
            0x34: 'LQI.%s %s, (%s++)' % (d, vf(t), vi(s)),
            0x35: 'SQI.%s %s, (%s++)' % (d, vf(s), vi(t)),
            0x36: 'LQD.%s %s, (--%s)' % (d, vf(t), vi(s)),
            0x37: 'SQD.%s %s, (--%s)' % (d, vf(s), vi(t)),
            0x38: 'DIV Q, %s%s, %s%s' % (vf(s), fsf, vf(t), ftf),
            0x39: 'SQRT Q, %s%s' % (vf(t), ftf),
            0x3A: 'RSQRT Q, %s%s, %s%s' % (vf(s), fsf, vf(t), ftf),
            0x3B: 'WAITQ',
            0x3C: 'MTIR %s, %s%s' % (vi(t), vf(s), fsf),
            0x3D: 'MFIR.%s %s, %s' % (d, vf(t), vi(s)),
            0x3E: 'ILWR.%s %s, (%s)' % (d, vi(t), vi(s)),
            0x3F: 'ISWR.%s %s, (%s)' % (d, vi(t), vi(s)),
            0x40: 'RNEXT.%s %s, R' % (d, vf(t)),
            0x41: 'RGET.%s %s, R' % (d, vf(t)),
            0x42: 'RINIT R, %s%s' % (vf(s), fsf),
            0x43: 'RXOR R, %s%s' % (vf(s), fsf),
            0x64: 'MFP.%s %s, P' % (d, vf(t)),
            0x68: 'XTOP %s' % vi(t),
            0x69: 'XITOP %s' % vi(t),
            0x6C: 'XGKICK %s' % vi(s),
            0x7B: 'WAITP',
        }
        if f in simple:
            return simple[f], None
        ep = {0x70: 'ESADD', 0x71: 'ERSADD', 0x72: 'ELENG', 0x73: 'ERLENG', 0x74: 'EATANxy',
              0x75: 'EATANxz', 0x76: 'ESUM'}
        if f in ep:
            return '%s P, %s' % (ep[f], vf(s)), None
        ef = {0x78: 'ESQRT', 0x79: 'ERSQRT', 0x7A: 'ERCPR', 0x7C: 'ESIN', 0x7D: 'EATAN',
              0x7E: 'EEXP'}
        if f in ef:
            return '%s P, %s%s' % (ef[f], vf(s), fsf), None
        return '?lower %08X' % w, None
    if op in (0x00, 0x01, 0x04, 0x05):
        if op == 0x00:
            return 'LQ.%s %s, %d(%s)' % (d, vf(t), imm11, vi(s)), None
        if op == 0x01:
            return 'SQ.%s %s, %d(%s)' % (d, vf(s), imm11, vi(t)), None
        return '%s.%s %s, %d(%s)' % ('ILW' if op == 4 else 'ISW', d, vi(t), imm11, vi(s)), None
    if op in (0x08, 0x09):
        imm15 = (w >> 10 & 0x7800) | (w & 0x7FF)
        return '%s %s, %s, 0x%X' % ('IADDIU' if op == 8 else 'ISUBIU', vi(t), vi(s), imm15), None
    if 0x10 <= op <= 0x13:
        name = ('FCEQ', 'FCSET', 'FCAND', 'FCOR')[op - 0x10]
        return '%s%s 0x%06X' % (name, '' if op == 0x11 else ' vi01,', w & 0xFFFFFF), None
    if 0x14 <= op <= 0x17:
        imm12 = (w >> 10 & 0x800) | (w & 0x7FF)
        name = ('FSEQ', 'FSSET', 'FSAND', 'FSOR')[op - 0x14]
        if op == 0x15:
            return 'FSSET 0x%03X' % imm12, None
        return '%s %s, 0x%03X' % (name, vi(t), imm12), None
    if op in (0x18, 0x1A, 0x1B):
        name = {0x18: 'FMEQ', 0x1A: 'FMAND', 0x1B: 'FMOR'}[op]
        return '%s %s, %s' % (name, vi(t), vi(s)), None
    if op == 0x1C:
        return 'FCGET %s' % vi(t), None
    target = addr + 1 + imm11
    if op == 0x20:
        return 'B 0x%03X' % target, target
    if op == 0x21:
        return 'BAL %s, 0x%03X' % (vi(t), target), target
    if op == 0x24:
        return 'JR %s' % vi(s), None
    if op == 0x25:
        return 'JALR %s, %s' % (vi(t), vi(s)), None
    br = {0x28: 'IBEQ', 0x29: 'IBNE'}
    if op in br:
        return '%s %s, %s, 0x%03X' % (br[op], vi(t), vi(s), target), target
    br = {0x2C: 'IBLTZ', 0x2D: 'IBGTZ', 0x2E: 'IBLEZ', 0x2F: 'IBGEZ'}
    if op in br:
        return '%s %s, 0x%03X' % (br[op], vi(s), target), target
    return '?lower %08X' % w, None


def pair_text(lo, up, addr):
    flags = ''.join(c for b, c in ((30, 'E'), (29, 'M'), (28, 'D'), (27, 'T')) if up >> b & 1)
    u = upper(up)
    if up >> 31 & 1:
        lt, tgt = 'LOI %g' % struct.unpack('<f', struct.pack('<I', lo))[0], None
    else:
        lt, tgt = lower(lo, addr)
    return ('[%s] ' % flags if flags else '') + u, lt, tgt


class Exe:
    def __init__(self, path):
        self.data = open(path, 'rb').read()

    def word(self, a):
        return struct.unpack_from('<I', self.data, a - 0x100000 + 0x800)[0]


def walk_vif(exe, a, end, out):
    """Prints the VIF codes in [a, end). Yields nothing; returns the MPG packets seen."""
    mpgs = []
    while a < end:
        w = exe.word(a)
        cmd, num, imm = w >> 24 & 0x7F, w >> 16 & 0xFF, w & 0xFFFF
        if cmd == 0x4A:
            n = num or 256
            out.append('%08X  VIF MPG %d pairs at micro 0x%03X' % (a, n, imm))
            p = a + 4
            if p % 8:
                p += 4
            for k in range(n):
                lo, up = exe.word(p), exe.word(p + 4)
                ut, lt, _ = pair_text(lo, up, imm + k)
                out.append('%08X  %03X  %-42s ; %s' % (p, imm + k, ut, lt))
                p += 8
            mpgs.append((a, p, imm, n))
            a = p
            continue
        name = VIF_NAMES.get(cmd, 'UNPACK' if cmd >= 0x60 else '?VIF%02X' % cmd)
        extra = {0x20: 1, 0x30: 4, 0x31: 4}.get(cmd, 0)
        args = [exe.word(a + 4 * (k + 1)) for k in range(extra)]
        out.append('%08X  VIF %s num=%d imm=0x%04X%s' % (a, name, num, imm,
                   (' data ' + ' '.join('%08X' % v for v in args)) if args else ''))
        if cmd in (0x50, 0x51) or cmd >= 0x60:
            out.append('          (payload not decoded: stop)')
            return mpgs, None
        a += 4 * (1 + extra)
    return mpgs, a


def walk(exe, start, end):
    """Walks the DMA chain from start. Returns (listing lines, packets, end of chain)."""
    out, packets, a = [], [], start
    while a < end:
        t = exe.word(a)
        qwc, tid = t & 0xFFFF, t >> 28 & 7
        if tid not in (1, 6) or qwc == 0:
            break
        nxt = a + 16 + qwc * 16
        out.append('%08X  DMA tag %s qwc=%d (next 0x%08X)' % (a, 'cnt' if tid == 1 else 'ret',
                   qwc, nxt))
        mpgs, _ = walk_vif(exe, a + 8, nxt, out)
        packets.append((a, nxt, mpgs))
        a = nxt
    return out, packets, a


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 1
    start, end = 0x3F9680, 0x403D30
    if '--from' in argv:
        start = int(argv[argv.index('--from') + 1], 0)
    if '--to' in argv:
        end = int(argv[argv.index('--to') + 1], 0)
    exe = Exe(argv[1])
    out, _, a = walk(exe, start, end)
    print('\n'.join(out))
    if a < end:
        print('%08X  end of the DMA chain; raw data up to 0x%08X:' % (a, end))
        for p in range(a, end, 16):
            print('%08X  %s' % (p, ' '.join('%08X' % exe.word(q) for q in range(p, min(p + 16, end), 4))))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
