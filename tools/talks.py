# Prints the talks with the rivals from your own copy of the program: those the game shows, and the unused ones of the second version (story/SECOND_SCRIPT.md).
#   python3 tools/talks.py <idas3_main_0C020000.bin> shown|unused [rival [talk]]        from readable/; numbers: Rival in story/rivals.h, Talk in story/screens.h
# The numbers of the unused rivals are others: see the table in story/SECOND_SCRIPT.md. The rows are the commands of story/script.h.
import glob,os,re,struct,sys
if len(sys.argv)<3 or sys.argv[2] not in('shown','unused'):sys.exit('usage: talks.py <idas3_main_0C020000.bin> shown|unused [rival [talk]]')
image=open(sys.argv[1],'rb').read();BASE=0x0C020000;unused=sys.argv[2]=='unused'
def word(a):return struct.unpack_from('<I',image,a-BASE)[0]
def text(a):
    if not BASE<=a<BASE+len(image):return None
    return image[a-BASE:image.index(0,a-BASE)].decode('euc_jp','replace')
def rows(a):
    out=[]
    while len(out)<3000:
        s=text(word(a+4*len(out)))
        if s is None:break
        out.append(s)
        if s[:2]=='@E' if unused else s[:1]=='E':break
    return out
filled={}                       # the program fills the table of the shown talks when it starts; where from is in the pages
if not unused:
    for f in glob.glob(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))+'/routines/*.txt'):
        for m in re.finditer(r'\[0x(0C3[56][0-9A-F]{4})\] = \[0x(0C[0-9A-F]{6})\];',open(f,encoding='utf8').read()):filled[int(m[1],16)]=int(m[2],16)
def talk(r,t):
    if unused:
        a=word(0x0C378B44+4*(24*r+t));return rows(a) if a else []
    a=word(0x0C31BB18+4*r)+32*t
    return rows(word(filled[a])) if a in filled else []
who=[int(x) for x in sys.argv[3:5]]
for r in who[:1] or range(26 if unused else 31):
    for t in who[1:] or range(24):
        s=talk(r,t)
        if s:print('=== rival',r,'talk',t);print('\n'.join(x.rstrip('\n') for x in s))
