# fpu_disasm.py ADDR COUNT : tools/mips_disasm.py output with the FPU and COP2 transfer instructions decoded.
import struct, subprocess, sys
a0=int(sys.argv[1],16); n=int(sys.argv[2])
d=open('extracted/SLES_546.24','rb').read()
off=lambda a:a-0x100000+0x800
out=subprocess.run(['py','tools/mips_disasm.py','extracted/SLES_546.24',hex(a0),str(n)],capture_output=True,text=True).stdout.splitlines()
def dec(w):
    op=w>>26
    if op==0x11:
        fmtc=(w>>21)&31; ft=(w>>16)&31; fs=(w>>11)&31; fd=(w>>6)&31; fn=w&63
        if fmtc==0: return 'mfc1 r%d, f%d'%(ft,fs)
        if fmtc==4: return 'mtc1 r%d, f%d'%(ft,fs)
        if fmtc==8: return 'bc1%s +%d'%('t' if (w>>16)&1 else 'f', (w&0xffff))
        if fmtc==0x10:
            names={0:'add',1:'sub',2:'mul',3:'div',4:'sqrt',5:'abs',6:'mov',7:'neg',0x16:'rsqrt',0x18:'adda',0x19:'suba',0x1a:'mula',0x1c:'madd',0x1d:'msub',0x1e:'madda',0x1f:'msuba',0x24:'cvt.w',0x28:'max',0x29:'min',0x30:'c.f',0x32:'c.eq',0x34:'c.lt',0x36:'c.le'}
            nm=names.get(fn,'fn%x'%fn)
            if fn in (0x18,0x19,0x1a,0x30,0x32,0x34,0x36): return '%s.s f%d, f%d'%(nm,fs,ft)
            if fn in (4,5,6,7,0x24): return '%s.s f%d, f%d'%(nm,fd,fs)
            return '%s.s f%d, f%d, f%d'%(nm,fd,fs,ft)
        if fmtc==0x14: return 'cvt.s.w f%d, f%d'%(fd,fs)
    if op==0x12:
        fmtc=(w>>21)&31; rt=(w>>16)&31; rd=(w>>11)&31
        if fmtc==1: return 'qmfc2 r%d, vf%d'%(rt,rd)
        if fmtc==2: return 'cfc2 r%d, vi%d'%(rt,rd)
        if fmtc==5: return 'qmtc2 r%d, vf%d'%(rt,rd)
        if fmtc==6: return 'ctc2 r%d, vi%d'%(rt,rd)
        return 'cop2 %08x'%w
    if op==0x31: return 'lwc1 f%d, %d(r%d)'%((w>>16)&31, struct.unpack('<h',struct.pack('<H',w&0xffff))[0], (w>>21)&31)
    if op==0x39: return 'swc1 f%d, %d(r%d)'%((w>>16)&31, struct.unpack('<h',struct.pack('<H',w&0xffff))[0], (w>>21)&31)
    return None
for line in out:
    p=line.split()
    if len(p)<2 or not p[0].startswith('0x'): continue
    a=int(p[0],16); w=int(p[1],16)
    s=dec(w)
    print(p[0], s if s else ' '.join(p[2:]))
