# Small SH-4 disassembler: python dis.py FILE BASE START END (hex)
import sys,struct
T='''mov #imm,rn|1110nnnniiiiiiii
mov.w @(D2,pc),rn|1001nnnndddddddd
mov.l @(D4,pc),rn|1101nnnndddddddd
mov rm,rn|0110nnnnmmmm0011
mov.b rm,@rn|0010nnnnmmmm0000
mov.w rm,@rn|0010nnnnmmmm0001
mov.l rm,@rn|0010nnnnmmmm0010
mov.b @rm,rn|0110nnnnmmmm0000
mov.w @rm,rn|0110nnnnmmmm0001
mov.l @rm,rn|0110nnnnmmmm0010
mov.b rm,@-rn|0010nnnnmmmm0100
mov.w rm,@-rn|0010nnnnmmmm0101
mov.l rm,@-rn|0010nnnnmmmm0110
mov.b @rm+,rn|0110nnnnmmmm0100
mov.w @rm+,rn|0110nnnnmmmm0101
mov.l @rm+,rn|0110nnnnmmmm0110
mov.b r0,@(e1,rm)|10000000mmmmeeee
mov.w r0,@(e2,rm)|10000001mmmmeeee
mov.l rm,@(e4,rn)|0001nnnnmmmmeeee
mov.b @(e1,rm),r0|10000100mmmmeeee
mov.w @(e2,rm),r0|10000101mmmmeeee
mov.l @(e4,rm),rn|0101nnnnmmmmeeee
mov.b rm,@(r0,rn)|0000nnnnmmmm0100
mov.w rm,@(r0,rn)|0000nnnnmmmm0101
mov.l rm,@(r0,rn)|0000nnnnmmmm0110
mov.b @(r0,rm),rn|0000nnnnmmmm1100
mov.w @(r0,rm),rn|0000nnnnmmmm1101
mov.l @(r0,rm),rn|0000nnnnmmmm1110
mova @(D4,pc),r0|11000111dddddddd
movt rn|0000nnnn00101001
swap.b rm,rn|0110nnnnmmmm1000
swap.w rm,rn|0110nnnnmmmm1001
xtrct rm,rn|0010nnnnmmmm1101
add rm,rn|0011nnnnmmmm1100
add #imm,rn|0111nnnniiiiiiii
cmp/eq #imm,r0|10001000iiiiiiii
cmp/eq rm,rn|0011nnnnmmmm0000
cmp/hs rm,rn|0011nnnnmmmm0010
cmp/ge rm,rn|0011nnnnmmmm0011
cmp/hi rm,rn|0011nnnnmmmm0110
cmp/gt rm,rn|0011nnnnmmmm0111
cmp/pz rn|0100nnnn00010001
cmp/pl rn|0100nnnn00010101
cmp/str rm,rn|0010nnnnmmmm1100
dt rn|0100nnnn00010000
exts.b rm,rn|0110nnnnmmmm1110
exts.w rm,rn|0110nnnnmmmm1111
extu.b rm,rn|0110nnnnmmmm1100
extu.w rm,rn|0110nnnnmmmm1101
neg rm,rn|0110nnnnmmmm1011
sub rm,rn|0011nnnnmmmm1000
mul.l rm,rn|0000nnnnmmmm0111
and rm,rn|0010nnnnmmmm1001
and #uimm,r0|11001001iiiiiiii
not rm,rn|0110nnnnmmmm0111
or rm,rn|0010nnnnmmmm1011
or #uimm,r0|11001011iiiiiiii
tst rm,rn|0010nnnnmmmm1000
tst #uimm,r0|11001000iiiiiiii
xor rm,rn|0010nnnnmmmm1010
shad rm,rn|0100nnnnmmmm1100
shld rm,rn|0100nnnnmmmm1101
shal rn|0100nnnn00100000
shar rn|0100nnnn00100001
shll rn|0100nnnn00000000
shlr rn|0100nnnn00000001
shll2 rn|0100nnnn00001000
shlr2 rn|0100nnnn00001001
shll8 rn|0100nnnn00011000
shlr8 rn|0100nnnn00011001
shll16 rn|0100nnnn00101000
shlr16 rn|0100nnnn00101001
bf L|10001011bbbbbbbb
bf/s L|10001111bbbbbbbb
bt L|10001001bbbbbbbb
bt/s L|10001101bbbbbbbb
bra L|1010llllllllllll
bsr L|1011llllllllllll
braf rn|0000nnnn00100011
bsrf rn|0000nnnn00000011
jmp @rn|0100nnnn00101011
jsr @rn|0100nnnn00001011
rts|0000000000001011
rte|0000000000101011
nop|0000000000001001
ldtlb|0000000000111000
ocbi @rn|0000nnnn10010011
ocbp @rn|0000nnnn10100011
ocbwb @rn|0000nnnn10110011
pref @rn|0000nnnn10000011
movca.l r0,@rn|0000nnnn11000011
ldc rn,sr|0100nnnn00001110
ldc rn,gbr|0100nnnn00011110
ldc rn,vbr|0100nnnn00101110
ldc rn,ssr|0100nnnn00111110
ldc rn,spc|0100nnnn01001110
ldc rn,dbr|0100nnnn11111010
ldc rn,rB_bank|0100nnnn1mmm1110
ldc.l @rn+,sr|0100nnnn00000111
ldc.l @rn+,gbr|0100nnnn00010111
ldc.l @rn+,vbr|0100nnnn00100111
ldc.l @rn+,ssr|0100nnnn00110111
ldc.l @rn+,spc|0100nnnn01000111
ldc.l @rn+,dbr|0100nnnn11110110
ldc.l @rn+,rB_bank|0100nnnn1mmm0111
lds rn,mach|0100nnnn00001010
lds rn,macl|0100nnnn00011010
lds rn,pr|0100nnnn00101010
lds rn,fpscr|0100nnnn01101010
lds rn,fpul|0100nnnn01011010
lds.l @rn+,mach|0100nnnn00000110
lds.l @rn+,macl|0100nnnn00010110
lds.l @rn+,pr|0100nnnn00100110
lds.l @rn+,fpscr|0100nnnn01100110
lds.l @rn+,fpul|0100nnnn01010110
stc sr,rn|0000nnnn00000010
stc gbr,rn|0000nnnn00010010
stc vbr,rn|0000nnnn00100010
stc ssr,rn|0000nnnn00110010
stc spc,rn|0000nnnn01000010
stc sgr,rn|0000nnnn00111010
stc dbr,rn|0000nnnn11111010
stc rB_bank,rn|0000nnnn1mmm0010
stc.l sr,@-rn|0100nnnn00000011
stc.l gbr,@-rn|0100nnnn00010011
stc.l vbr,@-rn|0100nnnn00100011
stc.l ssr,@-rn|0100nnnn00110011
stc.l spc,@-rn|0100nnnn01000011
stc.l sgr,@-rn|0100nnnn00110010
stc.l dbr,@-rn|0100nnnn11110010
stc.l rB_bank,@-rn|0100nnnn1mmm0011
sts mach,rn|0000nnnn00001010
sts macl,rn|0000nnnn00011010
sts pr,rn|0000nnnn00101010
sts fpscr,rn|0000nnnn01101010
sts fpul,rn|0000nnnn01011010
sts.l mach,@-rn|0100nnnn00000010
sts.l macl,@-rn|0100nnnn00010010
sts.l pr,@-rn|0100nnnn00100010
sts.l fpscr,@-rn|0100nnnn01100010
sts.l fpul,@-rn|0100nnnn01010010
fmov.s @rm+,frn|1111nnnnmmmm1001
fmov.s frm,@-rn|1111nnnnmmmm1011
fmov.s @rm,frn|1111nnnnmmmm1000
fmov.s frm,@rn|1111nnnnmmmm1010
fmov frm,frn|1111nnnnmmmm1100
fschg|1111001111111101
frchg|1111101111111101
mov.b r0,@(d1,gbr)|11000000dddddddd
mov.w r0,@(d2,gbr)|11000001dddddddd
mov.l r0,@(d4,gbr)|11000010dddddddd
mov.b @(d1,gbr),r0|11000100dddddddd
mov.w @(d2,gbr),r0|11000101dddddddd
mov.l @(d4,gbr),r0|11000110dddddddd'''
R=[]
for l in T.split('\n'):
    t,p=l.split('|');R.append((int(''.join('1' if c in'01' else '0' for c in p),2),int(''.join(c if c in'01' else '0' for c in p),2),t,p))
def field(p,w,k):
    v=0
    for i,c in enumerate(p):
        if c==k:v=v*2+(w>>(15-i)&1)
    return v
def dis(w,a,mem=None):
    for m,v,t,p in R:
        if w&m!=v:continue
        n=field(p,w,'n');mm=field(p,w,'m');i=field(p,w,'i');d=field(p,w,'d');e=field(p,w,'e');s=t
        if 'uimm' in s:s=s.replace('uimm','0x%x'%i)
        s=s.replace('imm',str(i-256 if i>127 else i))
        if 'pc)' in s:
            z=4 if 'D4' in s else 2;at=(a&~3 if z==4 else a)+4+d*z;x=''
            if mem:x=mem(at,z)
            s=s.replace('@(D%d,pc)'%z,'[%08x]%s'%(at,x))
        for z in(1,2,4):s=s.replace('d%d,'%z,'%d,'%(d*z)).replace('e%d,'%z,'%d,'%(e*z))
        if s.endswith(' L'):
            b=field(p,w,'b');l=field(p,w,'l');o=(b-256 if b>127 else b)if 'b'*8 in p else(l-4096 if l>2047 else l)
            s=s[:-1]+'%08x'%(a+4+o*2)
        s=s.replace('rB_','r%d_'%mm).replace('rm','r%d'%mm).replace('rn','r%d'%n)
        return s
    return '.word %04x'%w
if __name__=='__main__':
    b=open(sys.argv[1],'rb').read();base,s,e=[int(x,16)for x in sys.argv[2:5]]
    def mem(a,z):
        o=a-base
        return '=%0*x'%(z*2,int.from_bytes(b[o:o+z],'little'))if 0<=o<len(b)-3 else ''
    for a in range(s,e,2):
        w=struct.unpack_from('<H',b,a-base)[0];print('%08x %04x  %s'%(a,w,dis(w,a,mem)))
