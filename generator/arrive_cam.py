"""Python copy of the timing, camera and planets in arrive.h (labels, counter). Keep in step."""
import numpy as np
W,H=1080,1920; TA,TD0,TD1,RG=16.,28.4,30.,10.
QA=[.39,.72,1,1.524,5.203,9.537,19.19,30.07]; QN=[.9,2.6,.75,-2.75,-2.35,-2.0,1.75,2.65]; QR=[3.6,5,6.5,5,14,12,10,10]; NM=['Mercury','Venus','Earth','Mars','Jupiter','Saturn','Uranus','Neptune']
def ee(a,b,s): x=min(max((s-a)/(b-a),0),1); return x*x*x*(x*(x*6-15)+10)
def ds(s):
    t=[0,5.5,11,TA]; v=[31,12.2,8.7,0]; m=[-3,-1.,-.9,0]; s=min(max(s,0),TA); i=0 if s<t[1] else 1 if s<t[2] else 2; h=t[i+1]-t[i]; x=(s-t[i])/h
    return (2*x**3-3*x*x+1)*v[i]+(x**3-2*x*x+x)*h*m[i]+(-2*x**3+3*x*x)*v[i+1]+(x**3-x*x)*h*m[i+1]
def sc(s): d=ds(s); v=np.array([.35,0,-1]); return v/np.linalg.norm(v)*d
def planet(i,s): a=QN[i]+.10*s*QA[i]**-.75; return np.array([QA[i]*np.cos(a),0,QA[i]*np.sin(a)])
def nrm(v): return v/np.linalg.norm(v)
def wcam(s):
    L=np.log; l=L(10.5)+(L(52)-L(10.5))*ee(9.5,15.5,s)+(L(150)-L(52))*ee(20,23.3,s)+(L(10.9)-L(150))*ee(24.7,30.,s); cd=np.exp(l); dv=ee(25,29.8,s); el=.66*(1-dv)+.12*dv; az=.20+.008*s
    o=np.array([cd*np.sin(az)*np.cos(el),cd*np.sin(el),cd*np.cos(az)*np.cos(el)]); F=nrm(np.array([0,cd*.13*(1-dv),0])-o); R=nrm(np.cross(F,[0,1,0])); return o,F,R,np.cross(R,F),H*.5/np.tan(np.radians(20))
def proj(s,p): o,F,R,U,f=wcam(s); d=p-o; z=d@F; return W/2+f*(d@R)/z,H/2-f*(d@U)/z
def hidden(s,q):
    C=sc(s); 
    if np.linalg.norm(q-C)<RG: return True
    o=wcam(s)[0]; d=q-o; Lq=np.linalg.norm(d); d=d/Lq; oc=o-C; b=oc@d; k=b*b-(oc@oc-RG*RG); return b<0 and k>0 and -b-k**.5<Lq
T_SW=[next((t for t in np.arange(0,17,1/30) if np.linalg.norm(planet(i,t)-sc(t))<RG),None) for i in range(8)]
T_SUN=next(t for t in np.arange(0,17,1/30) if np.linalg.norm(sc(t))<RG)
if __name__=='__main__':
    print({n:t for n,t in zip(NM,T_SW)},'Sun',T_SUN); print([(n,[tuple(int(v) for v in proj(t,planet(i,t))) for t in (0,3,5,7)]) for i,n in enumerate(NM)])
