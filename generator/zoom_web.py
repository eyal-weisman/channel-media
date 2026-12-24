"""Small particle-mesh gravity simulation that grows a cosmic web from random noise. Writes web.bin (float32 x,y,z,bright), box = 1, target at 0."""
import numpy as np, sys
N=176; rng=np.random.default_rng(11); k=np.fft.fftfreq(N)*N*2*np.pi; kz=np.fft.rfftfreq(N)*N*2*np.pi; KX,KY,KZ=np.meshgrid(k,k,kz,indexing='ij'); K2=KX**2+KY**2+KZ**2; K2[0,0,0]=1
d=np.fft.rfftn(rng.standard_normal((N,N,N)))*np.sqrt(K2)**(-.75)*np.exp(-K2/(2*np.pi*46)**2); r=np.fft.irfftn(d,s=(N,)*3); d/=r.std()
q=(np.indices((N,)*3).reshape(3,-1).T+.5)/N
psi=np.stack([np.fft.irfftn(1j*K*d/K2,s=(N,)*3).ravel() for K in (KX,KY,KZ)],1)
D=.55; x=(q+psi*D)%1; v=psi.copy()
def acc(x):
    g=(x*N-.5); i=np.floor(g).astype(int); f=g-i; rho=np.zeros(N**3)
    W=[]
    for a in (0,1):
        for b in (0,1):
            for c in (0,1):
                w=(f[:,0] if a else 1-f[:,0])*(f[:,1] if b else 1-f[:,1])*(f[:,2] if c else 1-f[:,2]); j=((i[:,0]+a)%N*N+(i[:,1]+b)%N)*N+(i[:,2]+c)%N; rho+=np.bincount(j,w,N**3); W.append((j,w))
    dk=np.fft.rfftn(rho.reshape((N,)*3)-1); out=[]
    for K in (KX,KY,KZ):
        F=np.fft.irfftn(1j*K*dk/K2,s=(N,)*3).ravel(); out.append(sum(F[j]*w for j,w in W))
    return np.stack(out,1),rho.reshape((N,)*3)
D1=1.9; n=13; h=(D1-D)/n                        # growth-factor time: x' = v, v' = 1.5/D*(a/D - v)
for s in range(n):
    a,rho=acc(x); v+=h*1.5/D*(a/D-v); x=(x+v*h)%1; D+=h; print(s,rho.max(),flush=True)
a,rho=acc(x); c=N//2; w=8; sub=rho[c-w:c+w,c-w:c+w,c-w:c+w]; t=(np.array(np.unravel_index(sub.argmax(),sub.shape))+c-w+.5)/N
p=(x-t+.5)%1-.5; i=(x*N).astype(int)%N; b=rho[i[:,0],i[:,1],i[:,2]]
np.concatenate([p,b[:,None]],1).astype('<f4').tofile(sys.argv[1]); print(len(p),t)
