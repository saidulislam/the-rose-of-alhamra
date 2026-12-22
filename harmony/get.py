import io,pickletools,struct,zlib,hashlib,urllib.request
import numpy as np
from pathlib import Path
root=Path(__file__).parent
url='https://huggingface.co/datasets/Jyun-Ting/Harmony4D/resolve/main/test/05_sword2.zip?download=true&v=410990861'
start,end=409672365,410990861
with urllib.request.urlopen(urllib.request.Request(url,headers={'Range':f'bytes={start}-{end}'}),timeout=35) as resp:
 assert resp.status==206 and resp.headers['Content-Range'].startswith(f'bytes {start}-{end}/')
 data=resp.read(end-start+2)
assert len(data)==end-start+1
print(hashlib.sha256(data).hexdigest())
f=io.BytesIO(data);poses={}
while f.tell()<len(data):
 head=f.read(30)
 sign,ver,flags,codec,tm,dt,crc,clen,size,n,x=struct.unpack('<IHHHHHIIIHH',head)
 assert sign==0x04034b50 and codec==8
 name=f.read(n).decode();f.read(x)
 b=zlib.decompress(f.read(clen),-15)
 assert len(b)==size and zlib.crc32(b)==crc and b[:6]==b'\x93NUMPY'
 assert name.startswith('05_sword2/009_sword2/processed_data/poses3d/')
 # Extract numeric buffers without ever executing a pickle.
 ops=list(pickletools.genops(b[128:]));roles=[a for o,a,s in ops if isinstance(a,str) and a.startswith('aria')]
 assert roles==['aria01','aria02'],roles
 values=[np.frombuffer(a,'<f8').reshape(17,4,order='F') for o,a,s in ops if o.name=='BINBYTES' and len(a)==544]
 assert len(values)==2
 poses[int(name.split('/')[-1][:-4])]=values
out=np.array([poses[j] for j in range(1,1041)])
assert np.isfinite(out).all()
np.save(root/'paired.npy',out,allow_pickle=False)
print(out.shape,out[10,0].round(3))
