# Makes package/linux/shaders_made.bin: every shader the games can ask for, compiled by Windows (front/shaders.cpp). Run after a change to the shader sources.
import tempfile,subprocess,os,shutil,itertools,sys,struct,time
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\','/')+'/';W=tempfile.gettempdir().replace('\\','/')+'/sh4age_shaders'
def every(kind,fn,prof,**m):
    k=list(m);return[f'{kind} {fn} {prof} '+' '.join(f'{a}={b}' for a,b in zip(k,v)) for v in itertools.product(*[str(x) if isinstance(x,int) else x for x in m.values()])]
B='01'
def vs(kinds):return[l for k in kinds for l in every(k,'main','vs_5_0',pp_Gouraud=B,DIV_POS_Z='0',POSITION_ONLY=B,pp_TwoVolumes=B,LIGHT_ON=B,MODIFIER_VOLUME=B)]
def order(l,like): # the macros in the order the program names them
    w=l.split();d=dict(x.split('=',1) for x in w[3:]);return' '.join(w[:3]+[f'{n}={d[n]}' for n in like if n in d])
def names(f,kind,fn):
    b=[]
    for l in open(R+'package/shaders/'+f):
        w=l.rstrip('\n').split(' ')
        if w[:2]==[str(kind),fn] and all('=' in x for x in w[3:]) and len(w)-3>len(b):b=[x.split('=')[0] for x in w[3:]]
    return b
common=dict(DIV_POS_Z='0',pp_Texture=B,pp_UseAlpha=B,pp_IgnoreTexA=B,pp_ShadInstr='0123',pp_Offset=B,pp_FogCtrl='0123',pp_BumpMap='0',FogClamping=B,pp_Palette='012',cp_AlphaTest=B,pp_ClipInside=B)
jobs={}
for f,main in(('shaders_exact.txt',every(2,'main','ps_5_0',pp_Gouraud=B,pp_TwoVolumes=B,PASS='012',**common)),('shaders_fast.txt',every(2,'main','ps_4_0',pp_Gouraud=B,pp_TriLinear=B,DITHERING='0',**common))):
    seen=[l.rstrip('\n') for l in open(R+'package/shaders/'+f)];L=set(seen);L|={order(l,names(f,2,'main')) for l in main}
    for k in('0','1','5','6','7'):
        n=names(f,k,'main')
        if n:L|={order(l,n) for l in vs([k])}
    p='ps_5_0' if 'exact' in f else 'ps_4_0'
    for g in B:L.add(order(f'2 modifierVolume {p} pp_Gouraud={g} '+' '.join(f'{a}=0' for a in names(f,2,'main')[1:]),names(f,2,'main')))
    jobs[f]=sorted(L);print(f,len(L))
shutil.rmtree(W,ignore_errors=True);os.makedirs(W+'/build');os.makedirs(W+'/data/dc');os.makedirs(W+'/data/initdexp');os.makedirs(W+'/save')
shutil.copy(R+'build/IDAS_TEST.exe',W+'/SH.exe')
for f in jobs:open(W+'/data/dc/'+f,'w',newline='\n').write('\n'.join(jobs[f])+'\n')
for g in('initdexp',):
    for f in os.listdir(R+'data/'+g):
        if f.endswith(('.pic','.bin')):shutil.copy(R+'data/'+g+'/'+f,W+'/data/'+g)
t=time.time();e=dict(os.environ,IDAS_SHADERS=W+'/made.bin')
# both ways of drawing, with the menu open once, so that its shaders are in as well
open(W+'/s.txt','w').write('5 key 112 1\n8 key 112 0\n')
for a in('per-pixel (accurate)','per-strip (fast, least accurate)'):
    e['IDAS_SHADERS']=W+'/made_'+a[4]+a[5]+'.bin';r=subprocess.run([W+'/SH.exe','1','--test',W+'/out','--save',W+'/save','--cpu','jit','--script',W+'/s.txt','--frames','700','--set','alpha_sorting='+a],env=e);print(a,r.returncode,'%.0f s'%(time.time()-t))
rows={};blobs={};body=bytearray()
for f in sorted(os.listdir(W)):
    if not f.startswith('made_'):continue
    b=open(W+'/'+f,'rb').read();n=struct.unpack_from('<I',b,8)[0];at=12+16*n
    for i in range(n):
        k,o,s=struct.unpack_from('<QII',b,12+16*i);x=b[at+o:at+o+s]
        if x not in blobs:blobs[x]=len(body);body+=x
        rows[k]=(blobs[x],s)
all=b'SH4SHAD1'+struct.pack('<I',len(rows))+b''.join(struct.pack('<QII',k,*rows[k]) for k in sorted(rows))+bytes(body)
import lzma
os.makedirs(R+'package/linux',exist_ok=True);open(W+'/all.bin','wb').write(all)
z=lzma.compress(all,format=lzma.FORMAT_ALONE,filters=[{'id':lzma.FILTER_LZMA1,'preset':6,'dict_size':1<<26}])
open(R+'package/linux/shaders_made.bin','wb').write(z);print(len(rows),'shaders,',len(blobs),'different,',len(all)>>20,'MB, packed',len(z)>>10,'KB, %.0f s'%(time.time()-t))
