# Writes front/start_irq.h: what stands at 0C000100, 0C000400 and 0C000600 in place of the board's own start-up program. It keeps every register, calls the program's routine
# for this cause from the list at 0C0001C0, puts everything back.   python tools/sh4/irq.py
import re,sys,os
H=os.path.dirname(os.path.abspath(__file__))
from dis import R,dis
SAVE=0x0c003000;STACK=0x0c017ff0;LIST=0x0c0001c0
def word(line,at,labels):
    # finds the pattern whose text gives this line again
    line=' '.join(line.split())
    for m,v,t,p in R:
        if t.split()[0]!=line.split()[0]:continue
        free=[15-i for i,c in enumerate(p) if c not in '01']
        n=re.findall(r'r(\d+)',line);regs=[int(x)for x in n]
        for a in range(16) if 'n' in p else [0]:
            if 'n' in p and a not in regs:continue
            for b in(range(16) if 'm' in p else [0]):
                if 'm' in p and b not in regs:continue
                w=v
                def put(k,x):
                    nonlocal w
                    pos=[15-i for i,c in enumerate(p) if c==k]
                    for j,q in enumerate(reversed(pos)):w|=(x>>j&1)<<q
                put('n',a);put('m',b)
                im=re.search(r'#(-?\d+)',line)
                if 'i' in p and im:put('i',int(im[1])&255)
                if dis(w,at)==line:return w
    raise SystemExit('cannot say '+line)
def build(at,src):
    out=[];lits=[];code=[l.strip() for l in src.strip().split('\n')];end=at+2*len(code);end+=-end%4;
    for i,l in enumerate(code):
        a=at+2*i;m=re.match(r'lit (\w+),r(\d+)',l)
        if m:
            v=int(m[1],0)
            if v not in lits:lits.append(v)
            d=(end+4*lits.index(v)-((a&~3)+4))//4;assert 0<=d<256
            out.append(0xd000|int(m[2])<<8|d)
        else:out.append(word(l,a,{}))
    while len(out)*2+at<end:out.append(9)
    for v in lits:out+=[v&0xffff,v>>16]
    return out
fr=['fr%d'%i for i in(14,12,10,8,6,4,2,0)]
def entry(event):
    s=['mov.l r0,@-r15','mov.l r1,@-r15','lit 0x%x,r0'%(SAVE+0x104)]
    keep=['mov.l r%d,@-r0'%i for i in range(15,1,-1)]+['stc.l spc,@-r0','stc.l ssr,@-r0','stc.l gbr,@-r0','stc.l vbr,@-r0','sts.l pr,@-r0','sts.l mach,@-r0','sts.l macl,@-r0','sts.l fpul,@-r0','sts.l fpscr,@-r0']+['stc.l r%d_bank,@-r0'%i for i in range(7,-1,-1)]
    s+=keep+['sts fpscr,r2','lit 0x300000,r1','or r1,r2','lds r2,fpscr']
    s+=['fmov.s %s,@-r0'%f for f in fr]+['frchg']+['fmov.s %s,@-r0'%f for f in fr]
    s+=['lit 0x%x,r1'%event,'mov.l @r1,r4','shlr2 r4','shlr r4','lit 0x%x,r0'%LIST,'mov.l @(r0,r4),r4','lit 0x%x,r15'%STACK,'jsr @r4','nop']
    bank=len(keep)*4;fp=128
    s+=['lit 0x%x,r0'%(SAVE+0x104-bank-fp),'lit 0x%x,r1'%0x00140001,'lds r1,fpscr']  # as after frchg above: pairs, second bank out
    s+=['fmov.s @r0+,%s'%f for f in reversed(fr)]+['frchg']+['fmov.s @r0+,%s'%f for f in reversed(fr)]
    back=[k.replace('sts.l','lds.l').replace('stc.l','ldc.l') for k in reversed(keep)]
    s+=[re.sub(r'(\S+) (\S+),@-r0',r'\1 @r0+,\2',b) for b in back]
    s+=['mov.l @r15+,r1','mov.l @r15+,r0','rte','nop']
    return s

if __name__=='__main__':
    o='// Written by tools/sh4/irq.py: the interrupt entry, see there.\n'
    for n,at,e in(('Fault',0x0c000100,0xff000024),('Interrupt',0x0c000600,0xff000028)):
        w=build(at,'\n'.join(entry(e)));o+='static const u16 irq%s[]={%s};\n'%(n,','.join('0x%x'%x for x in w))
        if len(sys.argv)>1:
            for i,x in enumerate(w):print('%08x %s'%(at+2*i,dis(x,at+2*i,lambda a,z:'=%x'%(w[(a-at)//2]|(w[(a-at)//2+1]<<16)if(a-at)//2+1<len(w) else 0))))
    open(H+'/../../front/start_irq.h','w').write(o)
