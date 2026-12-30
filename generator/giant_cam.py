"""Python copy of the timing and phase-2 camera in giant.h (for counter and labels). Keep in step with giant.h."""
import numpy as np
T1,T2,T3=2.45,7.45,10.5; W,H=1080,1920
def ss(a,b,x): x=min(max((x-a)/(b-a),0),1); return x*x*(3-2*x)
def stars(s):
    if s<T1: p=min(max((s-.8)/1.6,0),1); q=1-(1-p)**2.2; return np.exp(np.log(616/2.8)*q)
    q=min(max((s-T1)/(T2-T1),0),1); return 215*10**(1-(1-q)**2)
def nrm(v): return v/np.linalg.norm(v)
def cam(o,ta,fov=40):
    F=nrm(ta-o); R=nrm(np.cross(F,[0,1,0])); U=np.cross(R,F); foc=H*.5/np.tan(fov*np.pi/360); return F,R,U,foc
def cam2(s):
    cd=40+14*ss(T1,T2+.2,s)-5*ss(T2+.2,9.2,s); el=.62-.08*ss(T1,T2,s); az=.35+.05*s
    dv=ss(9.2,T3,s)**2; R=.00465*stars(s); cd=cd*(1-dv)+R*1.03*dv; el=el*(1-dv)+.05*dv
    o=np.array([cd*np.sin(az)*np.cos(el),cd*np.sin(el),cd*np.cos(az)*np.cos(el)]); ta=np.array([0,cd*.13*(1-dv),0]); return o,ta
def proj(s,p):
    o,ta=cam2(s); F,R,U,foc=cam(o,ta); d=np.array(p)-o; z=d@F
    if z<.02: return None
    return W*.5+foc*(d@R)/z, H*.5-foc*(d@U)/z
PA=[1.524,5.203,9.537]; PAN=[0.30,2.05,0.70]
