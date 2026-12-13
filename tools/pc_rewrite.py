"""Rewrite src/*.c for the PC build: every `extern` declaration of a global named after its PS2
address (g_XXXXXXXX, s_XXXXXXXX for structures, g_XXXXXXXX_name for another view of the same
address) becomes an accessor into the PS2 memory block (see docs/port.md and
src/sw2e_mem.h). The sources stay as they are for the PS2 build; the rewritten copies go to an
output folder.

    py tools/pc_rewrite.py [--out build/pc/src] [--report] [file.c ...]

    extern int g_0045D7FC;          ->  #define g_0045D7FC (*(int *)PS2_MEM(0x0045D7FC))
    extern u8 g_00669D60[0x300];    ->  #define g_00669D60 (*(u8 (*)[0x300])PS2_MEM(0x00669D60))
    extern u8 g_00412680[];         ->  #define g_00412680 (*(u8 (*)[])PS2_MEM(0x00412680))
    extern struct {...} g_007BF680; ->  typedef struct {...} pc_t_007BF680;
                                        #define g_007BF680 (*(pc_t_007BF680 *)PS2_MEM(0x007BF680))

A global declared with a pointer type is reported. In PS2 memory it is a 4-byte address, so it
has to become a ps2ptr (or an array of them) before the PC build can use it.

One-dimension arrays of pointers (`extern const char *g_0042C730[0x2D3];`, tables of texts or
files) are rewritten at each use: the array is a view of 4-byte PS2 addresses (g_X_ps2arr),
`g_X[i]` reads one as a native pointer and `g_X[i] = v` stores v's PS2 address. Other uses (the
bare array, `&g_X[i]`) are reported.
"""
import glob
import os
import re
import sys

NAME = re.compile(r'\b[gs]_([0-9A-Fa-f]{8})(?:_\w+)?\b')


def statements(src):
    """(start, end) of each top-level `extern ...;` statement, braces included"""
    i = 0
    while True:
        m = re.compile(r'^extern\b', re.M).search(src, i)
        if not m:
            return
        j, depth = m.end(), 0
        while j < len(src):
            c = src[j]
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
            elif c == ';' and depth == 0:
                break
            j += 1
        yield m.start(), j + 1
        i = j + 1


def split_top(s, sep=','):
    out, depth, cur = [], 0, ''
    for c in s:
        if c in '([{':
            depth += 1
        elif c in ')]}':
            depth -= 1
        if c == sep and depth == 0:
            out.append(cur)
            cur = ''
        else:
            cur += c
    out.append(cur)
    return out


FNPTR = re.compile(r'\(\s*\*\s*(g_([0-9A-Fa-f]{8}))\s*(\[([^\]]*)\])?\s*\)\s*\(([^()]*)\)')


def rewrite_fnptr(body, report, fname):
    """function pointers stored in PS2 data: tables become views converting each PS2 code address
    to the PC function (sw2e_fntab, from the functions' address tags); single pointers, which the
    game sets itself, become PC variables"""
    ret = body[:body.index('(')].strip()
    out = []
    for m in FNPTR.finditer(body):
        name, addr, dims, n, args = m.group(1), m.group(2).upper(), m.group(3), m.group(4), m.group(5)
        if dims is not None:
            out.append('#define %s ((%s (**)(%s))sw2e_fntab(0x%s, %s))' % (name, ret, args, addr, n.strip() or '0'))
        else:
            out.append('%s (*%s)(%s);   /* a PC variable (PS2 0x%s) */' % (ret, name, args, addr))
            report.append('%s: function pointer %s kept as a PC variable' % (fname, name))
    if not out:
        report.append('%s: function pointer not understood: %s' % (fname, ' '.join(body.split())[:80]))
        return None
    return '\n'.join(out)


def rewrite_decl(text, report, fname, parr=None):
    """the replacement for one extern statement, or None to keep it"""
    body = text[len('extern'):-1].strip()
    if NAME.search(body) and '{' not in body and '(*' in body:
        return rewrite_fnptr(body, report, fname)
    if not NAME.search(body):
        return None
    # base type: up to the end of a struct body, or up to the first declarator
    if '{' in body:
        k = body.rindex('}') + 1
        base, rest = body[:k], body[k:]
    else:
        m = re.search(r'[\s*]*\b[gs]_[0-9A-Fa-f]{8}(?:_\w+)?\b', body)
        base, rest = body[:m.start()], body[m.start():]
    base = base.strip()
    if base.startswith('const '):
        base_q = base
    else:
        base_q = base
    out = []
    tname = None
    if not NAME.search(rest):
        return None                      # not a global named after its address
    if '{' in base:
        first = NAME.search(rest).group(1).upper()
        tname = 'pc_t_%s' % first
        out.append('typedef %s %s;' % (base, tname))
        base_q = tname
    for d in split_top(rest):
        d = d.strip()
        if not d:
            continue
        m = re.match(r'(\**)\s*([gs]_([0-9A-Fa-f]{8})(?:_\w+)?)\s*((?:\[[^\]]*\])*)\s*$', d)
        if not m:
            report.append('%s: not understood: %s' % (fname, d))
            return None
        stars, addr, dims = m.group(1), m.group(3).upper(), m.group(4)
        name = m.group(2)
        t = base_q + (' ' + stars if stars else '')
        if stars and parr is not None and dims.count('[') == 1:
            parr[name] = t
            out.append('#define %s_ps2arr ((ps2ptr *)PS2_MEM(0x%s))' % (name, addr))
            continue
        if stars:
            report.append('%s: pointer global %s (%s%s): make it a ps2ptr' % (fname, name, base_q, stars))
        fn_t = base_q.replace('const ', '').strip()
        if not stars and fn_t in FN_TYPEDEFS and dims.count('[') == 1 and int(addr, 16) < 0x460000:
            # a table of code addresses in the executable's data, through a typedef'd type
            n = dims[1:-1].strip() or '0'
            out.append('#define %s ((%s *)sw2e_fntab(0x%s, %s))' % (name, fn_t, addr, n))
            continue
        if dims.startswith('[]'):
            rest_dims = dims[2:]
            if rest_dims:
                out.append('#define %s ((%s (*)%s)PS2_MEM(0x%s))' % (name, t, rest_dims, addr))
            else:
                # an lvalue of incomplete array type, so `&g_X` (the array's address) works too
                out.append('#define %s (*(%s (*)[])PS2_MEM(0x%s))' % (name, t, addr))
        elif dims:
            out.append('#define %s (*(%s (*)%s)PS2_MEM(0x%s))' % (name, t, dims, addr))
        else:
            out.append('#define %s (*(%s *)PS2_MEM(0x%s))' % (name, t, addr))
    return '\n'.join(out)


def closing(s, k):
    """the index of the bracket closing s[k]"""
    depth = 0
    for e in range(k, len(s)):
        if s[e] in '([{':
            depth += 1
        elif s[e] in ')]}':
            depth -= 1
            if depth == 0:
                return e
    return -1


def statement_end(s, k):
    """the index of the ';' (or closing bracket / ',' at depth 0) ending the expression from k"""
    depth = 0
    for e in range(k, len(s)):
        c = s[e]
        if c in '([{':
            depth += 1
        elif c in ')]}':
            if depth == 0:
                return e
            depth -= 1
        elif (c == ';' or c == ',') and depth == 0:
            return e
    return len(s)


def rewrite_parr(res, parr, report, fname):
    """the uses of the pointer arrays (see the module comment)"""
    for name, t in parr.items():
        pat = re.compile(r'(?<![\w.])%s\b(?!_ps2arr)' % re.escape(name))
        out, i = [], 0
        while True:
            m = pat.search(res, i)
            if not m:
                out.append(res[i:])
                break
            out.append(res[i:m.start()])
            k = m.end()
            while k < len(res) and res[k] in ' \t':
                k += 1
            if k < len(res) and res[k] == '[':
                e = closing(res, k)
                idx = rewrite_parr(res[k + 1:e], {name: t}, report, fname)
                before = ''.join(out).rstrip()
                ma = re.match(r'\s*=(?!=)', res[e + 1:])
                if before.endswith('&') and not before.endswith('&&'):
                    report.append('%s: address of %s[...] (a ps2ptr *)' % (fname, name))
                    out.append('%s_ps2arr[%s]' % (name, idx))
                    i = e + 1
                elif ma:
                    v0 = e + 1 + ma.end()
                    v1 = statement_end(res, v0)
                    val = rewrite_parr(res[v0:v1], {name: t}, report, fname)
                    out.append('(%s_ps2arr[%s] = PS2_ADDR_ANY(%s))' % (name, idx, val.strip()))
                    i = v1
                else:
                    out.append('((%s)PS2_PTR(%s_ps2arr[%s]))' % (t, name, idx))
                    i = e + 1
            else:
                report.append('%s: %s used without an index (a ps2ptr view)' % (fname, name))
                out.append('%s_ps2arr' % name)
                i = m.end()
        res = ''.join(out)
    return res


FN_TYPEDEFS = set()


def ps2_only_ranges(src):
    """character ranges the PC build never compiles: the `#else` part of `#ifdef SW2E_PC` and the
    first part of `#ifndef SW2E_PC` (declarations there are the PS2 forms, not to be rewritten)"""
    ranges, stack, pos = [], [], 0
    for line in src.splitlines(True):
        t = line.strip()
        if re.match(r'#\s*if', t):
            kind = None
            if re.match(r'#\s*ifdef\s+SW2E_PC\b', t):
                kind = 'pc'
            elif re.match(r'#\s*ifndef\s+SW2E_PC\b', t):
                kind = 'ps2'
            stack.append([kind, pos + len(line) if kind == 'ps2' else None])
        elif re.match(r'#\s*else\b', t) and stack:
            top = stack[-1]
            if top[0] == 'pc':
                top[0], top[1] = 'ps2', pos + len(line)
            elif top[0] == 'ps2':
                ranges.append((top[1], pos))
                top[0], top[1] = 'pc', None
        elif re.match(r'#\s*endif\b', t) and stack:
            top = stack.pop()
            if top[0] == 'ps2':
                ranges.append((top[1], pos))
        pos += len(line)
    return ranges


def rewrite(src, report, fname):
    out, last = [], 0
    parr = {}
    FN_TYPEDEFS.clear()
    for m in re.finditer(r'typedef[^;{]*\(\s*\*\s*(\w+)\s*\)\s*\([^;]*\)\s*;', src):
        FN_TYPEDEFS.add(m.group(1))
    skip = ps2_only_ranges(src)
    for s, e in statements(src):
        if any(a <= s < b for a, b in skip):
            continue
        new = rewrite_decl(src[s:e], report, fname, parr)
        if new is None:
            continue
        out.append(src[last:s])
        out.append(new)
        last = e
    out.append(src[last:])
    res = ''.join(out)
    if parr:
        res = rewrite_parr(res, parr, report, fname)
    # the memory model header, after the typedefs
    if 'sw2e_mem.h' not in res:
        m = re.search(r'typedef unsigned int u32;\n', res)
        if m:
            res = res[:m.end()] + '\n#include "sw2e_mem.h"\n' + res[m.end():]
        else:
            report.append('%s: no u32 typedef, header not added' % fname)
    return res


def main():
    args = sys.argv[1:]
    outdir = os.path.join('build', 'pc', 'src')
    if '--out' in args:
        i = args.index('--out')
        outdir = args[i + 1]
        del args[i:i + 2]
    show = '--report' in args
    args = [a for a in args if a != '--report']
    files = args or sorted(glob.glob(os.path.join('src', '*.c')))
    os.makedirs(outdir, exist_ok=True)
    report = []
    for f in files:
        src = open(f, encoding='utf-8').read()
        open(os.path.join(outdir, os.path.basename(f)), 'w', encoding='utf-8', newline='\n').write(
            rewrite(src, report, os.path.basename(f)))
    for h in glob.glob(os.path.join('src', '*.h')):
        open(os.path.join(outdir, os.path.basename(h)), 'w', encoding='utf-8', newline='\n').write(
            open(h, encoding='utf-8').read())
    ptrs = [r for r in report if 'pointer global' in r]
    other = [r for r in report if 'pointer global' not in r]
    print('%d files rewritten to %s; %d pointer globals to convert; %d other notes'
          % (len(files), outdir, len(ptrs), len(other)))
    if show:
        print('\n'.join(report))


if __name__ == '__main__':
    main()
