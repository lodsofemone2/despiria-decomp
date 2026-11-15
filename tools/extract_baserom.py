import struct,sys
f=open(sys.argv[1],'rb'); BASE=45000
def sec(lba,n=1):
    out=b''
    for i in range(n):
        f.seek((lba-BASE+i)*2352+16); out+=f.read(2048)
    return out
pvd=sec(BASE+16); assert pvd[1:6]==b'CD001',pvd[:8]
root=pvd[156:156+34]; lba,size=struct.unpack('<I',root[2:6])[0],struct.unpack('<I',root[10:14])[0]
d=sec(lba,(size+2047)//2048); i=0
while i<len(d):
    l=d[i]
    if l==0: i=(i//2048+1)*2048; continue
    e=d[i:i+l]; nl=e[32]; name=e[33:33+nl]
    fl,fs=struct.unpack('<I',e[2:6])[0],struct.unpack('<I',e[10:14])[0]
    if name.startswith(b'1ST_READ'):
        data=sec(fl,(fs+2047)//2048)[:fs]; open(sys.argv[2],'wb').write(data); print(name,fl,fs)
    i+=l
