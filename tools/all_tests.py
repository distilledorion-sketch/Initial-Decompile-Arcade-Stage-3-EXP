#!/usr/bin/env python3
"""Builds or runs all the tests of verify/tests.txt, six at a time (JOBS=n: n at a time), and stops starting new ones after a number of seconds: a call on the user's machine may take
three minutes at most and a program left behind is stopped, so run it again until nothing says `later`.
   python3 -B all_tests.py build 150        builds into /tmp/prog (or $PROG) what is not there or older than one of its own sources
   python3 -B all_tests.py run 160          runs what has not passed since it was built
IMAGE is the path of your own copy of the program."""
import collections,os,re,subprocess,sys,time
from concurrent.futures import ThreadPoolExecutor
t0=time.time();mode=sys.argv[1];limit=float(sys.argv[2])
R=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));V=os.path.join(R,'verify');W=os.environ.get('PROG','/tmp/prog');os.makedirs(W,exist_ok=True)
IM=os.environ['IMAGE'] if mode!='build' else ''          # your own idas3_main_0C020000.bin
tests=[l.strip() for l in open(os.path.join(V,'tests.txt')) if l.strip() and l[0]!='#']
kept={}
def files(p):
    """a source with everything it includes"""
    if p not in kept:
        kept[p]={p}
        for f in re.findall(r'^\s*#include "([^"]+)"',open(p).read(),re.M):
            q=os.path.normpath(os.path.join(os.path.dirname(p),f))
            if os.path.exists(q):kept[p]=kept[p]|files(q)
    return kept[p]
def newest(n):return max(os.path.getmtime(f) for s in [os.path.join(V,'build.sh'),os.path.join(V,n+'.cpp')]+[os.path.join(R,s) for s in sources(n)] for f in (files(s) if s[-3:]!='.sh' else [s]))
def sources(n):
    m=re.search(r'^// needs: (.*)$',open(os.path.join(V,n+'.cpp')).read(),re.M);return m.group(1).split() if m else []
def step(l):
    if time.time()-t0>limit:return 'later'
    n,*o=l.split();exe=os.path.join(W,n);mark=exe+'.passed'
    if mode=='build':
        if os.path.exists(exe) and os.path.getmtime(exe)>=newest(n):return 'have'
        r=subprocess.run(['sh',os.path.join(V,'build.sh'),n,W]+[os.path.join(R,s) for s in sources(n)],capture_output=True,text=True)
        if r.returncode:print(n,'BUILD FAILED',(r.stdout+r.stderr)[-600:],flush=True);return 'bad'
        return 'built'
    if os.path.exists(mark) and os.path.getmtime(mark)>=os.path.getmtime(exe):return 'have'
    r=subprocess.run([exe,IM]+o,capture_output=True,text=True)
    if r.returncode or 'PASS' not in r.stdout:print(n,'FAILED',r.stdout[-600:],flush=True);return 'bad'
    open(mark,'w').write(r.stdout[-200:]);return 'passed'
with ThreadPoolExecutor(int(os.environ.get("JOBS",min(6,os.cpu_count())))) as p:print(dict(collections.Counter(p.map(step,tests))),'%.0f s'%(time.time()-t0))
