"""Shared timeline: places every narration line, then cuts the shots on them. Times in seconds."""
import json
FPS=24; GAP=.75; LEAD=4.2; TAIL={'rogue':1.6,'hole':1.8,'moon':1.8,'sun':2.0,'nstar':7.5}
EXTRA={('rogue',8):.6,('rogue',7):.3,('hole',3):.5,('moon',5):.5,('moon',7):.8,('moon',8):.8,('moon',9):.4,('sun',1):.7,('sun',9):1.2,('nstar',4):2.2,('nstar',6):.6,('nstar',10):.4,('nstar',11):.9,('intro',0):.9}
# shot: (section, name, line, offset from the start of that line)
CUES=[('rogue','r1',None,0),('rogue','r2',1,-.3),('rogue','r3',2,5.5),('rogue','r4',3,-.3),('rogue','r5',4,-.3),('rogue','r6',4,7.3),('rogue','r7',5,-.3),('rogue','r8',5,7.4),('rogue','r9',6,-.3),('rogue','r10',7,-.3),('rogue','r11',8,-.3),
('hole','h1',None,0),('hole','h2',1,-.3),('hole','h3',2,-.3),('hole','h4',3,-.3),('hole','h5',4,-.3),('hole','h6',5,-.3),('hole','h7',5,6.6),('hole','h8',6,-.3),('hole','h9',7,-.3),('hole','h10',8,-.3),('hole','h11',9,-.3),
('moon','m1',None,0),('moon','m2',1,-.3),('moon','m3',2,-.3),('moon','m4',3,-.3),('moon','m5',4,-.3),('moon','m6',6,-.3),('moon','m7',7,.9),('moon','m8',8,1.6),('moon','m9',9,-.3),('moon','m10',10,8.4),('moon','m11',11,-.3),
('sun','s1',None,0),('sun','s2',0,6.8),('sun','s3',1,-.2),('sun','s4',3,-.3),('sun','s5',4,-.3),('sun','s6',5,-.3),('sun','s7',6,-.3),('sun','s8',7,-.3),('sun','s9',8,-.3),('sun','s10',9,-.3),('sun','s11',9,5.1),('sun','s12',11,-.3),
('nstar','n1',None,0),('nstar','n2',1,-.3),('nstar','n3',2,-.3),('nstar','n4',3,6.5),('nstar','n5',4,.8),('nstar','n6',5,2.6),('nstar','n7',7,-.3),('nstar','n8',7,8.0),('nstar','n9',8,-.3),('nstar','n10',8,7.2),('nstar','n11',9,-.3),('nstar','n12',10,-.3),('nstar','n13',12,-.4)]
def build(timing):
    T=json.load(open(timing)); L={}; q=lambda x:round(x*FPS)/FPS
    t=1.0
    for x in T:
        if x['sec']!='intro': continue
        L[('intro',x['i'])]=(q(t),x['dur']); t+=x['dur']+GAP+EXTRA.get(('intro',x['i']),0)
    introEnd=q(t+.6); secs={}; t=introEnd
    for s in ['rogue','hole','moon','sun','nstar']:
        S=q(t); t=S+LEAD
        for x in T:
            if x['sec']!=s: continue
            L[(s,x['i'])]=(q(t),x['dur']); t+=x['dur']+GAP+EXTRA.get((s,x['i']),0)
        t=q(t-GAP+TAIL[s]); secs[s]=(S,t)
    st=[(s,n,secs[s][0] if l is None else q(L[(s,l)][0]+o)) for s,n,l,o in CUES]; shots=[]
    for i,(s,n,a) in enumerate(st):
        b=st[i+1][2] if i+1<len(st) and st[i+1][0]==s else secs[s][1]; shots.append((n,a,round(b-a,4)))
    return L,secs,shots,introEnd,t
if __name__=='__main__':
    import sys; L,secs,shots,ie,end=build(sys.argv[1]); print('intro',ie,'total',round(end/60,2),'min',secs)
    for x in shots: print(*x)
