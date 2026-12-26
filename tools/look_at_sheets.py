#!/usr/bin/env python3
"""Draws every picture of one of the game's flat sheets, with its number, into one overview. For looking at them on your own machine only:
the pictures are Sega's. Never put an overview into this folder or online.
   python3 look_at_sheets.py DISC_IMAGE OUT.png select/select [numbers, or 3-9]      (needs Pillow)
   python3 look_at_sheets.py DISC_IMAGE OUT.png sprite/credit/credit                 sprites, with their numbers; font/... shows the letters
DISC_IMAGE is the unpacked disc from its file system on: 0x800000 bytes behind the Naomi header, where the first sector of the ISO 9660 image is. This program does not unpack or decrypt anything.
Formats: ../models/model_file.h and ../models/textures.h. A corner whose first word has nothing in the top byte only starts a strip."""
import struct,sys,zlib
class Disc:
    def __init__(s,p):
        s.f=open(p,'rb');s.files={}
        r=s.at(17)[156:190];s.walk('',struct.unpack('<I',r[2:6])[0],struct.unpack('<I',r[10:14])[0])
    def at(s,n,k=1):s.f.seek(n*2048);return s.f.read(2048*k)
    def walk(s,path,lba,size):
        d=s.at(lba,(size+2047)//2048);p=0
        while p<size:
            n=d[p]
            if n==0:p=(p//2048+1)*2048;continue
            l=d[p+32];nm=d[p+33:p+33+l];nm=nm if l<2 else nm.decode('utf-16-be').encode('latin1','replace');a,z=struct.unpack('<I',d[p+2:p+6])[0],struct.unpack('<I',d[p+10:p+14])[0]
            if l>1 or nm not in(b'\0',b'\1'):
                q=path+'/'+nm.decode('latin1').split(';')[0]
                if d[p+25]&2:s.walk(q,a,z)
                else:s.files[q.lower()]=(q,a,z)
            p+=n
    def read(s,name):
        n=name.lower()
        for k in(n,n+'.nz'):
            for c in (k,k+'.'):
                if c in s.files:
                    _,a,z=s.files[c];b=s.at(a,(z+2047)//2048)[:z]
                    return zlib.decompress(b[32:]) if k.endswith('.nz') else b
        raise KeyError(name)
try:from PIL import Image,ImageDraw
except ImportError:pass            # reading the disc works without it, drawing does not
def order(w,h):
    # chip's zigzag: x in the odd bits, y in the even
    m=min(w,h);
    def sp(v):
        r=0
        for i in range(11):r|=(v>>i&1)<<2*i
        return r
    X=[sp(x&m-1)*2 for x in range(w)];Y=[sp(y&m-1) for y in range(h)]
    return [[(X[x]|Y[y])+(x//m+y//m)*m*m for x in range(w)] for y in range(h)]
def pix(k,v):
    if k==2:return ((v>>8&15)*17,(v>>4&15)*17,(v&15)*17,(v>>12)*17)
    if k==1:return ((v>>11)*255//31,(v>>5&63)*255//63,(v&31)*255//31,255)
    if k==0:return ((v>>10&31)*255//31,(v>>5&31)*255//31,(v&31)*255//31,255 if v>>15 else 0)
    return (v&255,)*3+(255,)
def texture(w,h,kind,b):
    c,a=kind&255,kind>>8&255;im=Image.new('RGBA',(w,h),(255,0,255,255))
    T={}
    def P(v):
        r=T.get(v)
        if r is None:r=T[v]=pix(c,v)
        return r
    if a in(1,2,13):
        if a==2:
            off=0;s=1
            while s<w:off+=s*s*2;s*=2
            b=b[off+2:] if 0 else b[off:]
        v=struct.unpack('<%dH'%(w*h),b[:2*w*h]);o=order(w,h);im.putdata([P(v[i]) for r in o for i in r])
    elif a==9:v=struct.unpack('<%dH'%(w*h),b[:2*w*h]);im.putdata([P(x) for x in v])
    elif a in(3,4):
        cb=struct.unpack('<1024H',b[:2048]);q=b[2048:]
        if a==4:
            off=1;s=1
            while s<w//2:off+=s*s;s*=2
            q=q[off:]
        o=order(w//2,h//2);px=im.load()
        for y in range(h//2):
            for x in range(w//2):
                e=4*q[o[y][x]];px[2*x,2*y]=P(cb[e]);px[2*x,2*y+1]=P(cb[e+1]);px[2*x+1,2*y]=P(cb[e+2]);px[2*x+1,2*y+1]=P(cb[e+3])
    elif a in(7,8):o=order(w,h);im.putdata([(b[i],)*3+(255,) for r in o for i in r])
    return im
class Sheet:     # D, the opened disc, has to be there
    def __init__(s,n):
        n='/model/'+n;t=D.read(n+'_tex.tbl');s.tb=D.read(n+'_tex.bin');s.t=[struct.unpack('<HHIII',t[i:i+16]) for i in range(0,len(t),16)]
        t=D.read(n+'_pol.tbl');o=struct.unpack('<%dI'%(len(t)//4),t);s.o=[x-o[0] for x in o];s.p=D.read(n+'_pol.bin');s.c={}
    def tex(s,i):
        if i not in s.c:
            w,h,k,a,_=s.t[i];s.c[i]=texture(w,h,k,s.tb[a-s.t[0][3]:])
        return s.c[i]
    def strips(s,i):
        a=s.o[i];r=[]
        if a>=len(s.p) or struct.unpack('<I',s.p[a:a+4])[0]!=256:return r
        for q in range(3):
            off,z=struct.unpack('<iI',s.p[a+64+8*q:a+72+8*q])
            if not off:continue
            p=a+64+8*q+off;e=p+z;t=-1;col=0xffffffff
            while p<e:
                w=struct.unpack('<8I',s.p[p:p+32]);k=w[0]>>8&15
                if k==5:t=struct.unpack('<i',s.p[p+36:p+40])[0];col=w[3];p+=64
                elif k==7:
                    f,n=w[6],w[7];sz=24 if f==10 else 32 if f in(74,14) else 0
                    if not sz:break
                    if f in(10,74):r.append((t,0xffffffff if f==74 else col,[struct.unpack('<I5f',s.p[p+32+sz*j:p+56+sz*j]) for j in range(n)]))
                    p+=32+sz*n
                else:p+=8
        return r
    def draw(s,i,im,f):
        for t,col,c in s.strips(i):
            if t<0:
                if col>>24==0:continue
                T=Image.new('RGBA',(8,8),(col>>16&255,col>>8&255,col&255,col>>24))
            else:
                T=s.tex(t)
                if col!=0xffffffff:
                    ch=T.split();m=(col>>16&255,col>>8&255,col&255,col>>24);T=Image.merge('RGBA',[x.point([v*k//255 for v in range(256)]) for x,k in zip(ch,m)])
            W,H=T.size
            for j in range(len(c)-2):
                q=c[j:j+3]
                if not q[2][0]>>24:continue
                d=[f(v[1],v[2]) for v in q];u=[(v[4]*W,v[5]*H) for v in q]
                x=[v[0] for v in d];y=[v[1] for v in d];x0,x1,y0,y1=int(min(x)),int(max(x))+1,int(min(y)),int(max(y))+1
                if x1-x0<1 or y1-y0<1 or x1-x0>3000 or y1-y0>3000:continue
                D_=(x[1]-x[0])*(y[2]-y[0])-(x[2]-x[0])*(y[1]-y[0])
                if abs(D_)<1e-6:continue
                A=[]
                for g in(0,1):
                    a=u[1][g]-u[0][g];b=u[2][g]-u[0][g];gx=(a*(y[2]-y[0])-b*(y[1]-y[0]))/D_;gy=(b*(x[1]-x[0])-a*(x[2]-x[0]))/D_
                    A+=[gx,gy,u[0][g]+gx*(x0-x[0])+gy*(y0-y[0])]
                big=T
                if min(u,key=lambda v:v[0])[0]<-1 or max(u,key=lambda v:v[0])[0]>W+1 or min(u,key=lambda v:v[1])[1]<-1 or max(u,key=lambda v:v[1])[1]>H+1:
                    ox=int(min(v[0] for v in u)//W);oy=int(min(v[1] for v in u)//H);nx=min(6,int(max(v[0] for v in u)//W)-ox+1);ny=min(6,int(max(v[1] for v in u)//H)-oy+1)
                    big=Image.new('RGBA',(W*nx,H*ny));[big.paste(T,(W*a,H*b)) for a in range(nx) for b in range(ny)]
                    A[2]-=ox*W;A[5]-=oy*H
                pc=big.transform((x1-x0,y1-y0),Image.AFFINE,A,Image.BILINEAR);mk=Image.new('L',pc.size);ImageDraw.Draw(mk).polygon([(a-x0,b-y0) for a,b in d],fill=255)
                pc.putalpha(Image.composite(pc.getchannel('A'),Image.new('L',pc.size),mk));im.alpha_composite(pc,(max(0,x0),max(0,y0))) if x0>=0 and y0>=0 else None
    def cell(s,i,W,H):
        v=[(q[1],q[2]) for _,_,c in s.strips(i) for q in c]
        if not v:return None
        x0,x1=min(a for a,_ in v),max(a for a,_ in v);y0,y1=min(b for _,b in v),max(b for _,b in v)
        k=min(100*1.0,(W-2)/max(x1-x0,1e-3),(H-2)/max(y1-y0,1e-3));im=Image.new('RGBA',(W+2,H+2),(70,110,90,255))
        s.draw(i,im,lambda x,y:((x-x0)*k,(y1-y)*k));return im,(x0,y0,x1,y1)
def overview(out,name,nums=None,W=190,H=96,cols=8):
    s=Sheet(name);nums=[n for n in(nums or range(len(s.o))) if n<len(s.o)];c=[]
    for n in nums:
        r=s.cell(n,W,H)
        if r:c.append((n,)+r)
    im=Image.new('RGB',((W+6)*cols,(H+18)*((len(c)+cols-1)//cols)),(30,30,30));d=ImageDraw.Draw(im)
    for j,(n,p,b) in enumerate(c):
        x,y=(W+6)*(j%cols),(H+18)*(j//cols);im.paste(p.convert('RGB'),(x,y+13));d.text((x+2,y),'%d  (%.2f %.2f)'%(n,b[0],b[3]),fill=(255,255,0))
    im.save(out);print(out,len(s.o),im.size)
def sprites(out,name):     # ../panels/sprites.h: _spr is the textures, _rip the corners. Textures lie upside down
    def table(n):b=D.read(n);return [struct.unpack('<4I',b[i:i+16]) for i in range(0,len(b)//16*16,16)]
    t=table(name+'_spr.tbl');data=D.read(name+'_spr.bin');cells=[]
    def tex(i):
        size,kind,at,_=t[i];w,h=size&0xffff,size>>16;b=data[at-t[0][2]:]
        return texture(w,h,kind,b).transpose(Image.FLIP_TOP_BOTTOM) if len(b)>=w*h*2 or kind>>8&255 not in(1,2,9,13) else None
    if (name+'_rip.tbl').lower() in D.files:cells=[(i,tex(e[0])) for i,e in enumerate(table(name+'_rip.tbl'))]
    else:cells=[(i,tex(i)) for i in range(len(t))]
    cells=[(i,p) for i,p in cells if p]                     # some tables are longer than their file
    W=min(256,max(p.size[0] for _,p in cells));H=min(128,max(p.size[1] for _,p in cells));W1=max(W,30)+6;n=max(1,1560//W1)
    im=Image.new('RGB',(W1*n,(H+16)*((len(cells)+n-1)//n)),(30,30,30));d=ImageDraw.Draw(im)
    for j,(i,p) in enumerate(cells):
        k=min(1,W/p.size[0],H/p.size[1]);p=p.resize((max(1,int(p.size[0]*k)),max(1,int(p.size[1]*k))));x,y=W1*(j%n),(H+16)*(j//n)
        g=Image.new('RGBA',p.size,(70,110,90,255));g.alpha_composite(p);im.paste(g.convert('RGB'),(x,y+13));d.text((x+2,y),str(i),fill=(255,255,0))
    im.save(out);print(out,len(cells),im.size)
if __name__=='__main__':
    D=Disc(sys.argv[1]);sys.argv.pop(1);a=[]
    if sys.argv[2].startswith(('sprite/','font/')):sprites(sys.argv[1],'/'+sys.argv[2]);sys.exit()
    for x in sys.argv[3:]:
        p=x.split('-');a+=range(int(p[0]),int(p[-1])+1)
    overview(sys.argv[1],sys.argv[2],a)
