"""Unpack one of the game's .nz files from your own copy:  unpack_nz.py FILE.nz OUT"""
import struct,sys,zlib

def unpack(data):
    size=struct.unpack_from('<I',data,28)[0]
    out=zlib.decompressobj().decompress(data[32:])
    if len(out)!=size:raise ValueError('expected %d bytes, got %d'%(size,len(out)))
    return out

if __name__=='__main__':
    if len(sys.argv)!=3:sys.exit(__doc__)
    open(sys.argv[2],'wb').write(unpack(open(sys.argv[1],'rb').read()))
