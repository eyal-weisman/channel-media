"""Python copy of the timing, camera and planets in vanish.h (labels, counter). Keep in step."""
import numpy as np
W,H=1080,1920; TV,TE,TD0,TD1,TDV=.8,14.5,11.9,12.7,10.6
QA=[.387,.723,1,1.524,5.203,9.537,19.19,30.07]; QN=[.2,2.5,1.0,-2.75,-2.35,-2.0,1.75,2.65]; QR=[12,16,17,13,22,20,16,16]; NM=['Mercury','Venus','Earth','Mars','Jupiter','Saturn','Uranus','Neptune']
LT=[TE,19.0,21.5,24.5,31.0,38.0,42.0]; LV=[-2.237,-1.1,0,.85,2.563,5.563,5.9]
def ee(a,b,s): x=min(max((s-a)/(b-a),0),1); return x*x*x*(x*(x*6-15)+10)
def tfront(i): return TV+QA[i]*(TE-TV)
def shellR(s): return max(0,s-TV)/(TE-TV)
def omg(i): return .05*QA[i]**-.75
def planet(i,s):
    tp=tfront(i); a=QN[i]+omg(i)*min(s,tp); p=np.array([QA[i]*np.cos(a),0,QA[i]*np.sin(a)])
    return p if s<=tp else p+np.array([-np.sin(a),0,np.cos(a)])*QA[i]*omg(i)*(s-tp)
def ldays(s): return float(np.interp(s,LT,LV))
def cdist(s): L=np.log; return np.exp(L(4.9)+(L(4.3)-L(4.9))*ee(1,TDV,s)+(L(.03)-L(4.3))*ee(TDV+.3,TD1,s))
def nrm(v): return v/np.linalg.norm(v)
def wcam(s):
    cd=cdist(s); dv=ee(TDV,TD1,s); el=1.0-.45*dv; az=.25+.010*s; t=planet(2,s)*ee(TDV,TDV+1.0,s)
    o=t+np.array([cd*np.sin(az)*np.cos(el),cd*np.sin(el),cd*np.cos(az)*np.cos(el)]); F=nrm(t+np.array([0,cd*.12*(1-dv),0])-o); R=nrm(np.cross(F,[0,1,0])); return o,F,R,np.cross(R,F),H*.5/np.tan(np.radians(20))
def proj(s,p):
    o,F,R,U,f=wcam(s); d=p-o; z=d@F
    return (W/2+f*(d@R)/z,H/2-f*(d@U)/z) if z>.02 else None
if __name__=='__main__':
    for t in (0,6,10.6,11,11.3,11.6,11.9,12.2):
        print(t,[NM[i]+str(tuple(int(v) for v in (proj(t,planet(i,t)) or (-1,-1)))) for i in range(4)],round(cdist(t),3))
    print('fronts',[round(tfront(i),2) for i in range(5)])
