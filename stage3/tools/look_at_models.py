#!/usr/bin/env python3
"""Draws the game's 3D models, with their numbers, into one overview. For looking at them on your own machine only:
the models are Sega's. Never put an overview or an unpacked file into this folder or online.
   python3 look_at_models.py DISC_IMAGE OUT.png MODEL WIDTH HEIGHT COLUMNS CELL...       (needs Pillow and g++; on Windows the g++ of WSL will do)
   python3 look_at_models.py disc.img out.png car/toyota_ae86t/toyota_ae86t 400 260 4 0 203 0+78+203@180,10
MODEL is a path below /model without _pol, or SHAPES=TEXTURES where the names differ; several files with commas count on (a course: k_ez, s_nm2 ... for all of its files).
CELL is a number, 3-9, or 1+2+3 for shapes together; then @turn,tilt[,zoom] in degrees; then #x,y,z,range to draw only what is near a place.
DISC_IMAGE is as for look_at_sheets.py. This program does not unpack or decrypt a disc."""
import os,re,shutil,subprocess,sys,tempfile
from PIL import Image,ImageDraw
from look_at_sheets import Disc
IN_WSL=os.name=='nt' and not shutil.which('g++')
def run(*command):subprocess.run((['wsl.exe','--'] if IN_WSL else [])+list(command),check=True)
def path(p):return re.sub(r'^([A-Za-z]):',lambda m:'/mnt/'+m[1].lower(),os.path.abspath(p).replace('\\','/')) if IN_WSL else p
def course(disc,folder):
    name=folder.split('_')[1];day=folder[:-1] if folder in('k_ez2','s_nm2','h_hd2','k_df2','s_uh2','n_sy2','k_tu2') else folder    # the night uses the pictures of the day
    shapes='course/%s/%s_pol'%(folder,name);textures='course/%s/%s_tex'%(day,day.split('_')[1])
    parts=('_a','_b','_c') if '/model/'+shapes+'_a.tbl' in disc.files else ('',)
    return ','.join(shapes+p+'='+textures for p in parts)
def main(image,out,model,width,height,columns,*cells):
    disc=Disc(image);width,height,columns=int(width),int(height),int(columns)
    if re.fullmatch(r'[a-z]_\w+',model):model=course(disc,model)
    with tempfile.TemporaryDirectory() as work:                                # everything unpacked is gone afterwards
        def fetch(name):
            place=os.path.join(work,name.replace('/','_'))
            for end in('.bin','.tbl'):
                with open(place+end,'wb') as f:f.write(disc.read('/model/'+name+end))
            return place
        files=[]
        for part in model.split(','):
            shapes,_,textures=part.partition('=')
            files.append(fetch(shapes if textures else shapes+'_pol')+'='+fetch(textures or shapes+'_tex'))
        wanted=[]
        for cell in cells:
            m=re.fullmatch(r'(\d+)-(\d+)(@.*)?',cell);wanted+=[str(i)+(m[3] or '') for i in range(int(m[1]),int(m[2])+1)] if m else [cell]
        program,picture=os.path.join(work,'draw'),os.path.join(work,'out.ppm')
        run('g++','-O2','-std=c++17','-o',path(program),path(os.path.join(os.path.dirname(os.path.abspath(__file__)),'look_at_models.cpp')))
        run(path(program),','.join('='.join(path(f) for f in pair.split('=')) for pair in files),path(picture),str(width),str(height),str(columns),*wanted)
        sheet=Image.open(picture);pen=ImageDraw.Draw(sheet)
        for k,cell in enumerate(wanted):pen.text((k%columns*width+2,k//columns*height),cell[:width//6],fill=(255,255,0))
        sheet.save(out)
if __name__=='__main__':
    if len(sys.argv)<8:sys.exit(__doc__)
    main(*sys.argv[1:])
