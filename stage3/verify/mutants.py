"""Check that a comparison test notices mistakes: nudge every number and flip every comparison in a readable source file,
one at a time, and require the test to fail each time.
usage: mutants.py SOURCE TEST.cpp IMAGE WORKDIR [first] [count] [test args...]
Other sources the test needs go in the environment variable EXTRA, separated by spaces. SECONDS_ALLOWED limits the time; the range in the summary is what was tried."""
import os,re,subprocess,sys,time
src,test,image,work=sys.argv[1:5];first=int(sys.argv[5]) if len(sys.argv)>5 else 0;count=int(sys.argv[6]) if len(sys.argv)>6 else 10**6;args=sys.argv[7:]
text=open(src).read();code=re.sub(r'//[^\n]*',lambda m:' '*len(m.group()),text)
edits=[]
for m in re.finditer(r'(?<![\w.])(\d+\.\d+(?:e-?\d+)?)f',code):
    v=float(m.group(1));edits.append((m.start(),m.end(),'%.9gf'%(v*1.01) if v else '0.01f'))
for m in re.finditer(r'(?<![\w.\[])(\d+)(?![\w.\]])',code):
    if '#include' in code[code.rfind('\n',0,m.start())+1:m.start()]:continue
    edits.append((m.start(),m.end(),str(int(m.group(1))+1)))
for m in re.finditer(r'(?<=[\w)\]])(<=|>=|==|!=|<|>)(?=[-\w(!])',code):
    line=code[code.rfind('\n',0,m.start())+1:code.find('\n',m.start())]
    if 'cast' in line and m.group() in '<>' and 'cast' in code[max(0,m.start()-12):m.start()]:continue
    if '#include' in line or 'template' in line or re.search(r'(int|float)>?$',code[max(0,m.start()-6):m.start()]):continue
    edits.append((m.start(),m.end(),{'<':'>=','>':'<=','<=':'>','>=':'<','==':'!=','!=':'=='}[m.group()]))
for m in re.finditer(r'&&|\|\|',code):edits.append((m.start(),m.end(),'||' if m.group()=='&&' else '&&'))
for m in re.finditer(r'(\+=|-=)',code):edits.append((m.start(),m.end(),'-=' if m.group()=='+=' else '+='))
edits.sort();flags=['g++','-std=c++17','-O1','-mfma','-ffp-contract=off','-w'];inc=['-I',os.path.dirname(os.path.abspath(src))]
obj=os.path.join(work,'test_%s.o'%os.path.basename(test));exe=os.path.join(work,'mutant_%s_%d'%(os.path.basename(src),first));cpp=exe+'.cpp'
if not os.path.exists(obj) or os.path.getmtime(obj)<max(os.path.getmtime(os.path.join(os.path.dirname(os.path.abspath(test)),f)) for f in os.listdir(os.path.dirname(os.path.abspath(test))) if f==os.path.basename(test) or f.endswith('.h')):subprocess.check_call(flags+['-O2','-c',test,'-o',obj])
others=[]
for extra in os.environ.get('EXTRA','').split():
    o=os.path.join(work,'extra_%s_%s_%d.o'%(os.path.basename(src),os.path.basename(extra),first));subprocess.check_call(flags+['-O2','-c',extra,'-o',o]);others.append(o)
killed=skipped=done=0;alive=[];stop=time.time()+float(os.environ.get('SECONDS_ALLOWED','1e9'))
for a,b,new in edits[first:first+count]:
    if time.time()>stop:break
    done+=1
    open(cpp,'w').write(text[:a]+new+text[b:]);where='line %d: %s -> %s   | %s'%(text.count('\n',0,a)+1,text[a:b],new,text[text.rfind('\n',0,a)+1:text.find('\n',a)].strip()[:90])
    if subprocess.run(flags+inc+[cpp,obj]+others+['-o',exe],stderr=subprocess.DEVNULL).returncode:skipped+=1;continue
    try:ok=subprocess.run([exe,image]+args,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,timeout=60).returncode==0
    except subprocess.TimeoutExpired:ok=False
    if ok:alive.append(where)
    else:killed+=1
print('of %d edits, %d..%d: caught %d, did not compile %d, NOT caught %d'%(len(edits),first,first+done,killed,skipped,len(alive)))
for x in alive:print('  ',x)
