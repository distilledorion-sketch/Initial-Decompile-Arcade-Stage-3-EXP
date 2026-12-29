# The start of a race on the real roads of the disc, Sega's code against the readable code, bit for bit (start_on_roads.cpp): every rival at home, and Bunta everywhere.
# Then what the early pace of some rivals is worth, and whether revs before GO help. DISC_IMAGE is as for look_at_sheets.py; the road files are Sega's and gone afterwards.
import concurrent.futures,os,subprocess,sys,tempfile
if len(sys.argv)<3:sys.exit('usage: start_drive.py <idas3_main_0C020000.bin> <DISC_IMAGE>')
from look_at_sheets import Disc
image=os.path.abspath(sys.argv[1]);here=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));d=Disc(sys.argv[2])
names=['k_ez_colli','s_nm_colli']+[c+'_colli_'+n for c in('h_hd','k_df','s_vh','s_uh','n_sy','k_tu') for n in'01']
names+=['PATH_'+c+w+'_0' for c in('ez','nm','ag','df','vh','ir','sh','tu','as') for w in'io']+['PATH_tui_1','PATH_tuo_1']      # the last two: the line of the Evolution V
with tempfile.TemporaryDirectory() as t:
    for n in names:
        with open(t+'/'+n.lower()+'.bin','wb') as f:f.write(d.read('/binary/'+n+'.bin'))
    subprocess.run(['g++','-std=c++20','-O2','-I',here+'/verify','-I',here,here+'/tools/start_on_roads.cpp','-o',t+'/start']+[here+'/'+f for f in('driving/start.cpp','loading/race.cpp','scenery/course_view.cpp',
        'race/race.cpp','race/collision.cpp','driving/driving.cpp','rival/rival.cpp','contact/contact.cpp','road/road.cpp')],check=True)
    def drive(job):
        done=subprocess.run([t+'/start',image,t,str(job[0]),job[1]],capture_output=True,text=True);return done.stdout+done.stderr
    with concurrent.futures.ThreadPoolExecutor(max(1,(os.cpu_count() or 2)//2)) as pool:
        for text in pool.map(drive,[(0,'r')]+[(c,mode) for mode in'se' for c in range(18)]):print(text,end='')
