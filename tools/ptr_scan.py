# ptrscan.py : lists pointer-width hazards in src/*.c for the PC build (PS2 data holds 4-byte
# addresses):
#  S  struct / union typedefs with plain pointer members (not SW2E_PFIELD / ps2ptr)
#  A  extern arrays of pointers with two or more dimensions (pc_rewrite handles 1-D only)
#  D  double-pointer reads of PS2 memory: (T **)PS2_PTR(...) indexed or dereferenced
#  R  raw PS2 addresses cast to pointers: (T *)0x00xxxxxx / 0x70xxxxxx not through PS2_PTR
#  F  function pointer members / arrays not going through PS2_FUNC
import re, glob, os, sys
rows = []
for f in sorted(glob.glob('src/*.c')):
    name = os.path.basename(f)
    t = open(f, encoding='utf-8').read()
    lines = t.split('\n')
    # S: typedef struct { ... } Name;
    for m in re.finditer(r'typedef\s+(?:struct|union)\s*\w*\s*\{(.*?)\}\s*(\w+)\s*;', t, re.S):
        body, tn = m.group(1), m.group(2)
        ln = t[:m.start()].count('\n') + 1
        mem = []
        fn = []
        for d in body.split(';'):
            d = re.sub(r'/\*.*?\*/', '', d, flags=re.S).strip()
            if not d or 'SW2E_PFIELD' in d or 'OBJ_FIELD' in d:
                continue
            if re.search(r'\(\s*\*\s*\w+\s*\)\s*\(', d):
                fn.append(re.search(r'\(\s*\*\s*(\w+)', d).group(1))
            elif '*' in d:
                mem.append(re.sub(r'\s+', ' ', d)[-40:])
        if mem:
            rows.append(('S', name, ln, '%s: %s' % (tn, '; '.join(mem[:6]) + (' ...' if len(mem) > 6 else ''))))
        if fn:
            rows.append(('F', name, ln, '%s: function pointer members %s' % (tn, ', '.join(fn))))
    for i, l in enumerate(lines, 1):
        s = re.sub(r'/\*.*?\*/', '', l)
        if re.match(r'\s*extern\s+[\w ]+\*+\s*g_\w+\s*\[[^\]]*\]\s*\[', s):
            rows.append(('A', name, i, l.strip()[:110]))
        if re.match(r'\s*extern\s+[\w ]+\(\s*\*\s*g_\w+\s*\[', s):
            rows.append(('F', name, i, l.strip()[:110]))
        if '#ifndef SW2E_PC' in s:
            continue
        for m in re.finditer(r'\(\s*[\w ]+\*\*\s*\)\s*PS2_PTR\(', s):
            rows.append(('D', name, i, l.strip()[:110]))
            break
        for m in re.finditer(r'\(\s*(?:const\s+)?[\w ]+\*+\s*\)\s*(0x(?:00[1-7]|70)[0-9A-Fa-f]{5,6})\b', s):
            rows.append(('R', name, i, l.strip()[:110]))
            break
kinds = sys.argv[1:] or ['S', 'A', 'D', 'R', 'F']
for k in kinds:
    sel = [r for r in rows if r[0] == k]
    print('== %s (%d)' % (k, len(sel)))
    for r in sel:
        print('%s %s:%d  %s' % r)
