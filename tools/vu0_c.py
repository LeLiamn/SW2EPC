# vu0_c.py ADDR COUNT [--c] [--sym] : disassembly with the VU0 macro code written as C-like float code
# (one statement per written component; --sym propagates the expressions and prints only what
# reaches memory or the MIPS registers, with matrix x vector / distance patterns named; --c only
# the VU0 lines). Plain MIPS / FPU lines come from fpu_disasm.py.
#   vfN.c   VU0 float registers (vf0 = 0,0,0,1)    ACC.c  accumulator    Q  the Q register
#   viN     integer registers (vi22 = Q, vi21 = I, ...)
# Micro subroutines named from what the port knows (pc_hw.c). --c prints only the VU lines.
import struct, subprocess, sys, os

S = os.path.dirname(os.path.abspath(__file__))
a0 = int(sys.argv[1], 16)
n = int(sys.argv[2], 0)
only = '--c' in sys.argv
R = ['zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
     's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra']
C = 'xyzw'
MICRO = {0x00: 'sin(vf1.x) -> vf1.x', 0x10: 'cos(vf1.x) -> vf1.x', 0x20: 'sincos(vf1.x) -> vf1.x sin, vf2.x cos',
         0x30: 'angle(vf1.x, vf2.x) -> vf1.x (atan2 x, z)', 0x50: 'node matrix (rotation vf?, translation)',
         0x70: 'turn about Y', 0x80: 'turn about Z (assumed)'}


def s16(v):
    return v - 0x10000 if v & 0x8000 else v


def dest(w):
    m = (w >> 21) & 15
    return [C[i] for i in range(4) if m & (8 >> i)]


def vf(r, c):
    if r == 0:
        return {'x': '0', 'y': '0', 'z': '0', 'w': '1'}[c]
    return 'vf%d.%s' % (r, c)


def ops3(w, expr, acc_out=False, acc_in=None):
    """expr(c) -> right side for component c"""
    fd = (w >> 6) & 31
    out = []
    for c in dest(w):
        lhs = 'ACC.%s' % c if acc_out else ('vf%d.%s' % (fd, c))
        out.append('%s = %s;' % (lhs, expr(c)))
    return ' '.join(out)


def macro(w):
    ft = (w >> 16) & 31
    fs = (w >> 11) & 31
    fd = (w >> 6) & 31
    fn = w & 63
    bc = C[fn & 3]
    if fn < 0x3C:
        if fn == 0x38:
            imm = ((w >> 6) & 0x7FFF) << 3
            return 'vcallms 0x%X  /* %s */' % (imm, MICRO.get(imm, 'micro subroutine'))
        if fn == 0x39:
            return 'vcallmsr vi27'
        g = fn >> 2
        base = {0: ('+', None), 1: ('-', None), 2: ('ACC+', '*'), 3: ('ACC-', '*'), 4: ('max', None),
                5: ('min', None), 6: ('*', None)}
        if fn < 0x1C:
            o, _ = base[g]
            b = lambda c: vf(ft, bc)
            if g in (0, 1):
                return ops3(w, lambda c: '%s %s %s' % (vf(fs, c), o, b(c)))
            if g == 2:
                return ops3(w, lambda c: 'ACC.%s + %s * %s' % (c, vf(fs, c), b(c)))
            if g == 3:
                return ops3(w, lambda c: 'ACC.%s - %s * %s' % (c, vf(fs, c), b(c)))
            if g == 4:
                return ops3(w, lambda c: 'max(%s, %s)' % (vf(fs, c), b(c)))
            if g == 5:
                return ops3(w, lambda c: 'min(%s, %s)' % (vf(fs, c), b(c)))
            if g == 6:
                return ops3(w, lambda c: '%s * %s' % (vf(fs, c), b(c)))
        t = {0x1C: ('*', 'Q'), 0x1E: ('*', 'I'), 0x20: ('+', 'Q'), 0x22: ('+', 'I'), 0x24: ('-', 'Q'),
             0x26: ('-', 'I')}
        if fn in t:
            o, r = t[fn]
            return ops3(w, lambda c: '%s %s %s' % (vf(fs, c), o, r))
        t = {0x21: ('+', 'Q'), 0x23: ('+', 'I'), 0x25: ('-', 'Q'), 0x27: ('-', 'I')}
        if fn in t:
            o, r = t[fn]
            return ops3(w, lambda c: 'ACC.%s %s %s * %s' % (c, o, vf(fs, c), r))
        if fn == 0x1D:
            return ops3(w, lambda c: 'max(%s, I)' % vf(fs, c))
        if fn == 0x1F:
            return ops3(w, lambda c: 'min(%s, I)' % vf(fs, c))
        t = {0x28: '%s + %s', 0x2A: '%s * %s', 0x2C: '%s - %s', 0x2B: 'max(%s, %s)', 0x2F: 'min(%s, %s)'}
        if fn in t:
            return ops3(w, lambda c: t[fn] % (vf(fs, c), vf(ft, c)))
        if fn == 0x29:
            return ops3(w, lambda c: 'ACC.%s + %s * %s' % (c, vf(fs, c), vf(ft, c)))
        if fn == 0x2D:
            return ops3(w, lambda c: 'ACC.%s - %s * %s' % (c, vf(fs, c), vf(ft, c)))
        if fn == 0x2E:   # vopmsub: fd.xyz = ACC - fs.yzx * ft.zxy
            p = {'x': ('y', 'z'), 'y': ('z', 'x'), 'z': ('x', 'y')}
            return ops3(w, lambda c: 'ACC.%s - %s * %s' % (c, vf(fs, p[c][0]), vf(ft, p[c][1])) if c in p else '?')
        it = (w >> 16) & 31
        is_ = (w >> 11) & 31
        id_ = (w >> 6) & 31
        if fn == 0x30:
            return 'vi%d = vi%d + vi%d;' % (id_, is_, it)
        if fn == 0x31:
            return 'vi%d = vi%d - vi%d;' % (id_, is_, it)
        if fn == 0x32:
            imm = (w >> 6) & 31
            return 'vi%d = vi%d + %d;' % (it, is_, imm - 32 if imm & 16 else imm)
        if fn == 0x34:
            return 'vi%d = vi%d & vi%d;' % (id_, is_, it)
        if fn == 0x35:
            return 'vi%d = vi%d | vi%d;' % (id_, is_, it)
        return 'cop2 %08x  /* unknown */' % w
    op = (fn & 3) | (((w >> 6) & 31) << 2)
    if op < 0x10:
        g = op >> 2
        b = C[op & 3]
        f = ['ACC.%%s = %s + %s;', 'ACC.%%s = %s - %s;', 'ACC.%%s = ACC.%%s + %s * %s;', 'ACC.%%s = ACC.%%s - %s * %s;'][g]
        out = []
        for c in dest(w):
            if g < 2:
                out.append(('ACC.%s = %s %s %s;') % (c, vf(fs, c), '+-'[g], vf(ft, b)))
            else:
                out.append(('ACC.%s = ACC.%s %s %s * %s;') % (c, c, '+-'[g - 2], vf(fs, c), vf(ft, b)))
        return ' '.join(out)
    if 0x10 <= op <= 0x13:
        sh = [0, 4, 12, 15][op & 3]
        return ' '.join('vf%d.%s = (float)(int)vf%d.%s%s;' % (ft, c, fs, c, ' / %d' % (1 << sh) if sh else '') for c in dest(w)) + '  /* vitof%d */' % sh
    if 0x14 <= op <= 0x17:
        sh = [0, 4, 12, 15][op & 3]
        return ' '.join('vf%d.%s = (int)(vf%d.%s%s);' % (ft, c, fs, c, ' * %d' % (1 << sh) if sh else '') for c in dest(w)) + '  /* vftoi%d: integer bits */' % sh
    if 0x18 <= op <= 0x1B:
        b = C[op & 3]
        return ' '.join('ACC.%s = %s * %s;' % (c, vf(fs, c), vf(ft, b)) for c in dest(w))
    t = {0x1C: ('*', 'Q'), 0x1E: ('*', 'I'), 0x20: ('+', 'Q'), 0x22: ('+', 'I'), 0x24: ('-', 'Q'), 0x26: ('-', 'I')}
    if op in t:
        o, r = t[op]
        return ' '.join('ACC.%s = %s %s %s;' % (c, vf(fs, c), o, r) for c in dest(w))
    t = {0x21: ('+', 'Q'), 0x23: ('+', 'I'), 0x25: ('-', 'Q'), 0x27: ('-', 'I')}
    if op in t:
        o, r = t[op]
        return ' '.join('ACC.%s = ACC.%s %s %s * %s;' % (c, c, o, vf(fs, c), r) for c in dest(w))
    if op == 0x1D:
        return ' '.join('vf%d.%s = fabsf(%s);' % (ft, c, vf(fs, c)) for c in dest(w))
    if op == 0x1F:
        return 'vclipw vf%d.xyz, vf%d.w' % (fs, ft)
    if op == 0x28:
        return ' '.join('ACC.%s = %s + %s;' % (c, vf(fs, c), vf(ft, c)) for c in dest(w))
    if op == 0x2C:
        return ' '.join('ACC.%s = %s - %s;' % (c, vf(fs, c), vf(ft, c)) for c in dest(w))
    if op == 0x2A:
        return ' '.join('ACC.%s = %s * %s;' % (c, vf(fs, c), vf(ft, c)) for c in dest(w))
    if op == 0x29:
        return ' '.join('ACC.%s = ACC.%s + %s * %s;' % (c, c, vf(fs, c), vf(ft, c)) for c in dest(w))
    if op == 0x2D:
        return ' '.join('ACC.%s = ACC.%s - %s * %s;' % (c, c, vf(fs, c), vf(ft, c)) for c in dest(w))
    if op == 0x2E:   # vopmula: ACC.xyz = fs.yzx * ft.zxy
        p = {'x': ('y', 'z'), 'y': ('z', 'x'), 'z': ('x', 'y')}
        return ' '.join('ACC.%s = %s * %s;' % (c, vf(fs, p[c][0]), vf(ft, p[c][1])) for c in dest(w) if c in p)
    if op == 0x2F:
        return 'vnop'
    if op == 0x30:
        return ' '.join('vf%d.%s = %s;' % (ft, c, vf(fs, c)) for c in dest(w))
    if op == 0x31:
        r = {'x': 'y', 'y': 'z', 'z': 'w', 'w': 'x'}
        return ' '.join('vf%d.%s = %s;' % (ft, c, vf(fs, r[c])) for c in dest(w)) + '  /* vmr32 */'
    fsf = C[(w >> 21) & 3]
    ftf = C[(w >> 23) & 3]
    if op == 0x38:
        return 'Q = %s / %s;' % (vf(fs, fsf), vf(ft, ftf))
    if op == 0x39:
        return 'Q = sqrtf(%s);' % vf(ft, ftf)
    if op == 0x3A:
        return 'Q = %s / sqrtf(%s);' % (vf(fs, fsf), vf(ft, ftf))
    if op == 0x3B:
        return 'vwaitq'
    if op == 0x3C:
        return 'vi%d = (int)vf%d.%s;  /* vmtir */' % (ft, fs, fsf)
    if op == 0x3D:
        return ' '.join('vf%d.%s = vi%d;' % (ft, c, fs) for c in dest(w)) + '  /* vmfir */'
    return 'cop2 %08x  /* special2 op %x */' % (w, op)


def dec(w):
    op = w >> 26
    if op == 0x36:
        return 'vf%d = *(vec4 *)(%s + %d);  /* lqc2 */' % ((w >> 16) & 31, R[(w >> 21) & 31], s16(w & 0xFFFF))
    if op == 0x3E:
        return '*(vec4 *)(%s + %d) = vf%d;  /* sqc2 */' % (R[(w >> 21) & 31], s16(w & 0xFFFF), (w >> 16) & 31)
    if op != 0x12:
        return None
    rs = (w >> 21) & 31
    rt = (w >> 16) & 31
    rd = (w >> 11) & 31
    if w & (1 << 25):
        return macro(w)
    if rs == 1:
        return '%s = vf%d (128 bits; low word .x);  /* qmfc2 */' % (R[rt], rd)
    if rs == 2:
        return '%s = %s;  /* cfc2 */' % (R[rt], {22: 'Q', 21: 'I', 20: 'R'}.get(rd, 'vi%d' % rd))
    if rs == 5:
        return 'vf%d = %s (128 bits; .x = low word);  /* qmtc2 */' % (rd, R[rt])
    if rs == 6:
        return '%s = %s;  /* ctc2 */' % ({22: 'Q', 21: 'I', 20: 'R'}.get(rd, 'vi%d' % rd), R[rt])
    return 'cop2 %08x' % w


d = open('extracted/SLES_546.24', 'rb').read()
off = lambda v: v - 0x100000 + 0x800
fl = subprocess.run(['py', os.path.join(S, 'fpu_disasm.py'), '%x' % a0, str(n)], capture_output=True, text=True).stdout.splitlines()
sym = '--sym' in sys.argv
import re
env = {'vf31.' + c: '1' for c in 'xyzw'}   # set up by 0x00117FA0
TOK = re.compile(r'\b(vf\d+\.[xyzw]|ACC\.[xyzw]|Q|I)\b')
NUM = re.compile(r'^-?\d+(\.\d+)?$')
ATOM = re.compile(r'^[\w.@\[\]]+$')


def get(tok):
    if tok.startswith('vf0.'):
        return '1' if tok.endswith('w') else '0'
    return env.get(tok, tok)


def wrap(e):
    return e if NUM.match(e) or ATOM.match(e) or (e.startswith('sqrtf(') and e.endswith(')') and e.count('(') == 1) else '(' + e + ')'


def simp(e):
    m = re.match(r'^(-?[\d.]+) ([-+*/]) (-?[\d.]+)$', e)
    if m:
        a, o, b = float(m.group(1)), m.group(2), float(m.group(3))
        if o != '/' or b != 0:
            v = a + b if o == '+' else a - b if o == '-' else a * b if o == '*' else a / b
            return '%g' % v
    for pat, rep in ((r'^0 \+ (.*)$', r'\1'), (r'^(.*) \+ 0$', r'\1'), (r'^(.*) - 0$', r'\1'),
                     (r'^(.*) \* 1$', r'\1'), (r'^1 \* (.*)$', r'\1'), (r'^(.*) / 1$', r'\1')):
        e = re.sub(pat, rep, e)
    if re.match(r'^0 \* |.* \* 0$', e) and e.count(' ') == 2:
        return '0'
    if e.startswith('(') and e.endswith(')') and e.count('(') == 1:
        e = e[1:-1]
    return e

MATVEC = re.compile(r'\(\(\(([\w@]+)@(-?\d+)\[(\d)\] \* ([\w@\[\]]+?)\[0\]\) \+ \1@(-?\d+)\[\3\] \* \4\[1\]\) \+ \1@(-?\d+)\[\3\] \* \4\[2\]\) \+ \1@(-?\d+)\[\3\] \* \4\[3\]')


def pretty(e):
    def mv(m):
        b, o0, c, v = m.group(1), int(m.group(2)), m.group(3), m.group(4)
        return 'MV(%s@%d, %s)[%s]' % (b, o0, v, c)
    e = MATVEC.sub(mv, e)
    e = DIST3.sub(lambda m: 'dist3(%s, %s)' % (m.group(1), m.group(2)), e)
    e = LEN3.sub(lambda m: 'len3(%s)' % m.group(1), e)
    return e


A_ = r'([\w@\[\]]+?)'
DIST3 = __import__('re').compile(r'sqrtf\(\(\(\(\(' + A_ + r'\[0\] - ' + A_ + r'\[0\]\) \* \(\1\[0\] - \2\[0\]\)\) \+ \(\1\[1\] - \2\[1\]\) \* \(\1\[1\] - \2\[1\]\)\) \+ \(\1\[2\] - \2\[2\]\) \* \(\1\[2\] - \2\[2\]\)\)\)')
LEN3 = __import__('re').compile(r'sqrtf\(\(\(\(' + A_ + r'\[0\] \* \1\[0\]\) \+ \1\[1\] \* \1\[1\]\) \+ \1\[2\] \* \1\[2\]\)\)')


def run_sym(a, s):
    if s.startswith('vcallms'):
        imm = int(s.split()[1], 16)
        print('%08x   /* vcallms 0x%X: %s; vf1.x = %s, vf2.x = %s */' % (a, imm, MICRO.get(imm, '?'), get('vf1.x'), get('vf2.x')))
        for c in 'xyzw':
            env['vf1.' + c] = 'm%X_1%s' % (imm, c)
            env['vf2.' + c] = 'm%X_2%s' % (imm, c)
        return
    m = re.match(r'^vf(\d+) = \*\(vec4 \*\)\((\w+) \+ (-?\d+)\);', s)
    if m:
        for i, c in enumerate('xyzw'):
            env['vf%s.%s' % (m.group(1), c)] = '%s@%s[%d]' % (m.group(2), m.group(3), i)
        return
    m = re.match(r'^\*\(vec4 \*\)\((\w+) \+ (-?\d+)\) = vf(\d+);', s)
    if m:
        ex = [pretty(get('vf%s.%s' % (m.group(3), c))) for c in 'xyzw']
        gen = [re.sub(r'\)\[%d\]' % i, ')[i]', re.sub(r'(?<![\w@])([\w]+@-?\d+)\[%d\]' % i, r'\1[i]', e)) for i, e in enumerate(ex)]
        gen = [re.sub(r'\.%s\b' % c, '.c', e) for e, c in zip(gen, 'xyzw')]
        if len(set(gen)) == 1 and '[i]' in gen[0] or len(set(gen)) == 1 and '.c' in gen[0]:
            print('%08x   for i: %s@%s[i] = %s;' % (a, m.group(1), m.group(2), gen[0]))
        elif len(set(gen[:3])) == 1 and ('[i]' in gen[0] or '.c' in gen[0]):
            print('%08x   for i < 3: %s@%s[i] = %s;  [3] = %s;' % (a, m.group(1), m.group(2), gen[0], ex[3]))
        else:
            for i in range(4):
                print('%08x   %s@%s[%d] = %s;' % (a, m.group(1), m.group(2), i, ex[i]))
        return
    m = re.match(r'^vf(\d+) = (\w+) \(128', s)
    if m:
        env['vf%s.x' % m.group(1)] = '%s@%x' % (m.group(2), a)
        for c in 'yzw':
            env['vf%s.%s' % (m.group(1), c)] = '%s@%x.%s' % (m.group(2), a, c)
        return
    m = re.match(r'^(\w+) = vf(\d+) \(128', s)
    if m:
        print('%08x   %s = %s;' % (a, m.group(1), pretty(get('vf%s.x' % m.group(2)))))
        return
    m = re.match(r'^(\w+) = Q;', s)
    if m:
        print('%08x   %s = %s;' % (a, m.group(1), pretty(get('Q'))))
        return
    if s.startswith('vnop') or s.startswith('vwaitq'):
        return
    stmts = [x.strip() for x in s.split(';')]
    new = {}
    for st in stmts:
        if '/*' in st:
            st = st[:st.index('/*')].strip()
        if '=' not in st:
            continue
        l, r = [x.strip() for x in st.split('=', 1)]
        if not TOK.fullmatch(l):
            print('%08x   /* ? %s */' % (a, st))
            continue
        r = TOK.sub(lambda mm: wrap(get(mm.group(1))), r)
        new[l] = simp(r)
    env.update(new)


for line in fl:
    p = line.split(None, 1)
    if not p or not p[0].startswith('0x'):
        continue
    a = int(p[0], 16)
    w = struct.unpack_from('<I', d, off(a))[0]
    s = dec(w)
    if sym:
        if s:
            run_sym(a, s)
        elif not only:
            print(line)
        continue
    if s:
        print('%s   %s' % (p[0], s))
    elif not only:
        print(line)
