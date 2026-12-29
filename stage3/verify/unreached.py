"""List instructions that are reachable in the original routine but were not executed by a test.
usage: COVERAGE=1 driving_test ... > log; unreached.py IMAGE ENTRY END log"""
import struct,sys
b=open(sys.argv[1],'rb').read();entry,end=int(sys.argv[2],16),int(sys.argv[3],16)
w=lambda a:struct.unpack_from('<H',b,a-0xc020000)[0]
missed={int(x,16) for x in open(sys.argv[4]).read().split() if len(x)==8 and x[0]=='0' and all(c in '0123456789ABCDEF' for c in x)}
seen=set();todo=[entry]
while todo:
    a=todo.pop()
    while entry<=a<end and a not in seen:
        seen.add(a);i=w(a);h=i>>8;d8=(i&0xff)-((i&0x80)<<1);d12=(i&0xfff)-((i&0x800)<<1)
        if h in(0x89,0x8b):todo.append(a+4+2*d8)
        elif h in(0x8d,0x8f):seen.add(a+2);todo.append(a+4+2*d8);a+=4;continue
        elif i>>12==0xa:seen.add(a+2);a=a+4+2*d12;continue
        elif i>>12==0xb or i&0xf0ff==0x400b:seen.add(a+2);a+=4;continue
        elif i==0x000b or i&0xf0ff==0x402b:seen.add(a+2);break
        a+=2
gap=sorted(seen&missed);print('reachable',len(seen),'executed',len(seen)-len(gap),'not executed',len(gap));print(' '.join('%08X'%a for a in gap))
