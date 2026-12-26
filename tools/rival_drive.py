# The rivals on the real roads of the disc. First how long each takes when left alone, Takumi and Kai also without the corners set by hand for them; then
# whole races, Sega's code against the readable code, bit for bit (rival_on_roads.cpp). DISC_IMAGE is as for look_at_sheets.py; the road files are Sega's and gone afterwards.
import concurrent.futures,os,subprocess,sys,tempfile
if len(sys.argv)<3:sys.exit('usage: rival_drive.py <idas3_main_0C020000.bin> <DISC_IMAGE>')
from look_at_sheets import Disc
image=os.path.abspath(sys.argv[1]);here=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));d=Disc(sys.argv[2])
names=['k_ez_colli','s_nm_colli']+[c+'_colli_'+n for c in('h_hd','k_df','s_vh','s_uh','n_sy','k_tu') for n in'01']
names+=['PATH_'+c+w+'_0' for c in('ez','nm','ag','df','vh','ir','sh','tu','as') for w in'io']+['PATH_tui_1','PATH_tuo_1']      # the last two: the line of the Evolution V
with tempfile.TemporaryDirectory() as t:
    for n in names:
        with open(t+'/'+n.lower()+'.bin','wb') as f:f.write(d.read('/binary/'+n+'.bin'))
    s=open(here+'/rival/rival.cpp',encoding='utf8').read();a='    switch(d.settings.opponent){'
    assert s.count(a)==1
    s=s.replace(a,'    switch(d.settings.opponent>=kNobuhiko?d.settings.opponent:0){').replace('"../','"'+here+'/').replace('"rival.h"','"'+here+'/rival/rival.h"')
    open(t+'/plain.cpp','w',encoding='utf8').write(s)
    def build(job):
        name,rival=job
        subprocess.run(['g++','-std=c++20','-O2','-I',here+'/verify','-I',here,here+'/tools/rival_on_roads.cpp',rival,'-o',t+'/'+name]+[here+'/'+f for f in('race/race.cpp','race/collision.cpp','driving/driving.cpp','contact/contact.cpp','road/road.cpp')],check=True)
    def drive(job):
        name,c,mode=job
        return subprocess.run([t+'/'+name,image,t,str(c),mode],capture_output=True,text=True).stdout
    with concurrent.futures.ThreadPoolExecutor(max(1,(os.cpu_count() or 2)//2)) as pool:
        list(pool.map(build,(('drive',here+'/rival/rival.cpp'),('plain',t+'/plain.cpp'))))
        alone=[pool.submit(drive,('drive',c,'t')) for c in range(18)]
        plain=[pool.submit(drive,('plain',c,'t')) for c in(6,10)]
        races=[pool.submit(drive,('drive',c,'r')) for c in(16,6,7,14,15,10,4,5,0,1,2,3,8,9,11,12,13,17)]
        for f in alone:print(f.result(),end='')
        for f in plain:print(''.join('without his own corners: '+l+'\n' for l in f.result().splitlines() if ' Takumi ' in l or ' Kai ' in l),end='')
        for f in races:print(f.result(),end='')
