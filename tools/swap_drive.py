# What does it change that the game looks for the road with front and rear swapped (contact/README.md)? Drives the same inputs with and without it.
#   python3 tools/swap_drive.py <idas3_main_0C020000.bin> [DISC_IMAGE]          from readable/, needs g++; writes only into a temporary folder
# Without a disc on made-up roads. With one on the real roads, all cars and courses. DISC_IMAGE is as for look_at_sheets.py; the road files are Sega's and gone afterwards.
import concurrent.futures,os,subprocess,sys,tempfile
if len(sys.argv)<2:sys.exit('usage: swap_drive.py <idas3_main_0C020000.bin> [DISC_IMAGE]')
image=os.path.abspath(sys.argv[1]);here=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
s=open(here+'/contact/contact.cpp',encoding='utf8').read()
def change(a,b):
    global s
    assert s.count(a)==1,a
    s=s.replace(a,b)
change('#include "contact.h"','#include "contact.h"\n#include <utility>\nextern int g_variant;')
change('for(int i=0;i<4;++i){wheel[i]=pose.to_world(local_wheel[i]);corner[i]=pose.to_world(local_corner[i]);}',
    'const auto put=[](Vec3 v){if(g_variant){v.z=-v.z;if(g_variant==1)v.x=-v.x;}return v;};\n'
    '    for(int i=0;i<4;++i){wheel[i]=pose.to_world(put(local_wheel[i]));corner[i]=pose.to_world(put(local_corner[i]));}')
change('    const float front=wheel[0].y','    float front=wheel[0].y')
change('    const float plus=','    if(g_variant)std::swap(front,rear);                     // the body has to stand as before\n    float plus=')
change('    car.pitch=slope_angle(','    if(g_variant==1)std::swap(plus,minus);\n    car.pitch=slope_angle(')
with tempfile.TemporaryDirectory() as t:
    open(t+'/contact.cpp','w',encoding='utf8').write(s.replace('"../','"'+here+'/').replace('"contact.h"','"'+here+'/contact/contact.h"'))
    disc=sys.argv[2] if len(sys.argv)>2 else None
    src=[here+('/tools/swap_on_roads.cpp' if disc else '/tools/swap_drive.cpp'),t+'/contact.cpp']+[here+'/'+f for f in('race/race.cpp','race/collision.cpp','driving/driving.cpp','rival/rival.cpp')+(('road/road.cpp',) if disc else ())]
    subprocess.run(['g++','-std=c++20','-O2','-I',here+'/verify','-I',here,*src,'-o',t+'/drive'],check=True)
    if not disc:sys.exit(subprocess.run([t+'/drive',image]).returncode)
    from look_at_sheets import Disc
    d=Disc(disc)
    names=['k_ez_colli','s_nm_colli']+[c+'_colli_'+n for c in('h_hd','k_df','s_vh','s_uh','n_sy','k_tu') for n in'01']+['PATH_'+c+w+'_0' for c in('ez','nm','ag','df','vh','ir','sh','tu','as') for w in'io']
    for n in names:
        with open(t+'/'+n.lower()+'.bin','wb') as f:f.write(d.read('/binary/'+n+'.bin'))
    def drive(job):return subprocess.run([t+'/drive',image,t,str(job[1]),str(job[1]),'1.05','0','1',*job[0]],capture_output=True,text=True).stdout
    with concurrent.futures.ThreadPoolExecutor(max(1,(os.cpu_count() or 2)//2)) as pool:
        for text in pool.map(drive,[(mode,c) for mode in((),('o',),('t',)) for c in range(18)]):print(text,end='')
