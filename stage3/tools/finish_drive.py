# Whole races on the real roads of the disc, Sega's code against the readable code, bit for bit (finish_on_roads.cpp): clocks, check points, goal, who won, and what goes on the card.
# With the word phases the races run in Sega's own main loop with the standby, the countdown and the finish (phases_on_roads.cpp).
# With the word linked two whole cabinets race each other (linked_on_roads.cpp).
# With the word attack the unused all-course attack is driven, four passes in a row (attack_on_roads.cpp); the numbers are then attacks, 0 to 11.
# With the word after the result page, the shop and the screens behind it follow each race (after_on_roads.cpp).
# Every rival at home, Bunta and a time attack everywhere. DISC_IMAGE is as for look_at_sheets.py; the road files are Sega's and gone afterwards.
import concurrent.futures,os,subprocess,sys,tempfile
if len(sys.argv)<3:sys.exit('usage: finish_drive.py <idas3_main_0C020000.bin> <DISC_IMAGE> [seed] [t: readable code alone, quick] [x: with five minutes more] [course directions, as 0,5,14] [phases, linked, attack or after]')
from look_at_sheets import Disc
image=os.path.abspath(sys.argv[1]);here=os.path.dirname(os.path.dirname(os.path.abspath(__file__)));d=Disc(sys.argv[2]);seed=sys.argv[3] if len(sys.argv)>3 else '1';mode='t' if 't' in sys.argv[4:] else 'f'
courses=next(([int(c) for c in a.split(',')] for a in sys.argv[4:] if a not in('f','t','x','phases','linked','attack','after')),range(12 if 'attack' in sys.argv[4:] else 18))
names=['k_ez_colli','s_nm_colli']+[c+'_colli_'+n for c in('h_hd','k_df','s_vh','s_uh','n_sy','k_tu') for n in'01']
names+=['PATH_'+c+w+'_0' for c in('ez','nm','ag','df','vh','ir','sh','tu','as') for w in'io']+['PATH_tui_1','PATH_tuo_1']      # the last two: the line of the Evolution V
strips=[c+'_path'+e for c in('k_ez','s_nm','h_hd','k_df','s_vh','s_uh','n_sy','k_tu') for e in('','_l','_r')]
with tempfile.TemporaryDirectory() as t:
    for folder,files in(('/binary/',names),('/path/',strips)):
        for n in files:
            with open(t+'/'+n.lower()+'.bin','wb') as f:f.write(d.read(folder+n+'.bin'))
    program=('after' if 'after' in sys.argv else 'attack' if 'attack' in sys.argv else 'linked' if 'linked' in sys.argv else 'phases' if 'phases' in sys.argv else 'finish')+'_on_roads.cpp'
    sources=['tools/'+program,'driving/start.cpp','loading/race.cpp','scenery/course_view.cpp','race/race.cpp','race/collision.cpp','driving/driving.cpp','rival/rival.cpp','contact/contact.cpp','road/road.cpp','rules/rules.cpp',
        'rules/course_path.cpp','rules/finish.cpp','rules/experience.cpp','rules/race_flow.cpp','rules/lights.cpp','rules/events.cpp','sequence/turns.cpp','cars/car_drawn.cpp','versus/link.cpp','versus/linked_race.cpp']
    if 'after' in sys.argv:sources+=['story/rivals.cpp','story/selection.cpp','story/screens.cpp','story/screens_result.cpp','story/screens_upgrade.cpp','garage/garage.cpp','bunta/bunta.cpp','time_attack/time_attack.cpp','records/ranking.cpp','sequence/race_part.cpp','versus/versus.cpp']
    threads=max(1,(os.cpu_count() or 2)//2)
    def build(i):subprocess.run(['g++','-std=c++20','-O2','-I',here+'/verify','-I',here,'-c',here+'/'+sources[i],'-o',f'{t}/{i}.o'],check=True)
    with concurrent.futures.ThreadPoolExecutor(threads) as pool:list(pool.map(build,range(len(sources))))
    subprocess.run(['g++','-o',t+'/finish']+[f'{t}/{i}.o' for i in range(len(sources))],check=True)
    phases=any(w in sys.argv for w in('phases','linked','after'));after='after' in sys.argv;jobs=[(c,p) for c in courses for p in(('0','1','2') if phases else('',))]+[(c,p+' l') for c in courses for p in('0','1','2') if after]                 # a direction's races in three parts, so that no thread is left with all of Akina
    def drive(job):
        c,part=job;done=subprocess.run([t+'/finish',image,t,str(c),mode,seed]+(part.split() if phases else['x']*('x' in sys.argv[4:])),capture_output=True,text=True);return done.stdout+done.stderr
    with concurrent.futures.ThreadPoolExecutor(threads) as pool:
        for text in pool.map(drive,jobs):print(text,end='',flush=True)
