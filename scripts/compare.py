import sys,struct,glob,numpy as np
r=lambda f:(lambda b:np.frombuffer(b[8:]).reshape(struct.unpack('q',b[:8])[0],-1))(open(f,'rb').read())
m={d:r(glob.glob(d+'/dsyevd_rank0_call5_n29*')[0]) for d in('inp_2x8','inp_1x8','inp_2x4')}
e={d:np.linalg.eigvalsh(x) for d,x in m.items()}
for d in m: print(d,'finite',np.isfinite(m[d]).all(),'|G-GT|',abs(m[d]-m[d].T).max(),'|G-G(1x8)|',abs(m[d]-m['inp_1x8']).max(),'|eig-eig(1x8)|',abs(e[d]-e['inp_1x8']).max(),'smallest gap',np.diff(e[d]).min())
