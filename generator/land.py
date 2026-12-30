"""land.py <sun|giant> <out.png> [scale%] [samples]: mountain lake seen from the shore; same scene, different star. Unit = 100 m."""
import bpy,sys,math,numpy as np,subprocess,os,time
mode,out=sys.argv[1:3]; pct=int(sys.argv[3]) if len(sys.argv)>3 else 50; spp=int(sys.argv[4]) if len(sys.argv)>4 else 48
N=1200; S=130. # terrain side in units; camera at y=0 looking to +y
X,Y=np.meshgrid(np.linspace(-S/2,S/2,N),np.linspace(-12,S-12,N))
def noise(x,y,seed):
    r=np.random.default_rng(seed); g=r.uniform(0,2*np.pi,(256,256)); xi=np.floor(x).astype(int); yi=np.floor(y).astype(int); u=x-xi; v=y-yi
    d=lambda a,b:np.cos(g[(yi+b)&255,(xi+a)&255])*(u-a)+np.sin(g[(yi+b)&255,(xi+a)&255])*(v-b); f=lambda t:t*t*t*(t*(t*6-15)+10); U,V=f(u),f(v)
    return (d(0,0)*(1-U)+d(1,0)*U)*(1-V)+(d(0,1)*(1-U)+d(1,1)*U)*V
def fbm(x,y,o,seed,ridge=False):
    s=0;a=1;w=1
    for i in range(o):
        n=noise(x,y,seed+i)*1.5
        if ridge: n=(1-abs(n))**2; s=s+a*n*w; w=np.clip(n*1.3,0,1)
        else: s=s+a*n
        x=x*2.03+7.1;y=y*2.03+3.7;a*=.5
    return s
sm=lambda a,b,x:(lambda q:q*q*(3-2*q))(np.clip((x-a)/(b-a),0,1))
if not os.path.exists('h.npy'):
    wx=X+3*fbm(X/14,Y/14,3,50); wy=Y+3*fbm(X/14+9,Y/14,3,60)
    R=fbm(wx/26,wy/26,9,3,True)
    lake=np.hypot((X+1.5*np.sin(Y/9))/(11+np.clip(Y,0,60)*.10),(Y-22)/20.3); m=sm(.85,2.6,lake+.18*fbm(X/7,Y/7,4,20)); far=sm(38,85,Y); side=sm(8,45,abs(X))
    R=np.clip(R,0,None); R=R/R.max()*1.9; R=R**.85
    H=m*(1.2+R*(4.2+7.5*far+3.2*side))+m*1.0*fbm(X/3,Y/3,5,30)-1.3*(1-sm(.75,1.15,lake+.10*fbm(X/3,Y/3,4,21)))
    H=(H/S*1.0).astype('f4'); H.tofile('h.f32'); subprocess.run(['./erode','h.f32',str(N),'900000'],check=True); np.save('h.npy',np.fromfile('h.f32','f4').reshape(N,N)*S)
H=np.load('h.npy'); H=np.where(H>10,10+(H-10)*.62,H); from scipy.ndimage import gaussian_filter as GF; H=np.where(H>9,GF(H,1.6),H); bank=np.exp(-((Y-1.1)/1.0)**2)*.30+np.exp(-((abs(X)-(1.0+.42*np.clip(Y,0,9)))/.9)**2)*(Y>.3)*(Y<9)*.34*np.clip(1-Y/9,0,1); H=np.maximum(H,bank-.12+.03*fbm(X*2,Y*2,4,99)); gy,gx=np.gradient(H,S/(N-1)); slope=np.hypot(gx,gy)
bpy.ops.wm.read_factory_settings(use_empty=True); sc=bpy.context.scene
STAR={'sun':dict(ang=.53,az=17,el=17.0,col=(1,.93,.80),e=5.0,haze=(.40,.54,.72),L=210),'giant':dict(ang=43.,az=15,el=21.,col=(1,.42,.13),e=4.5,haze=(.50,.125,.035),L=150)}[mode]
def haze(nt,sh): # aerial perspective: blend to the haze colour with distance from the camera
    n,l=nt.nodes,nt.links; c=n.new('ShaderNodeCameraData'); a=n.new('ShaderNodeMath'); a.operation='DIVIDE'; a.inputs[1].default_value=-STAR['L']; e=n.new('ShaderNodeMath'); e.operation='EXPONENT'; o=n.new('ShaderNodeMath'); o.operation='SUBTRACT'; o.inputs[0].default_value=1
    l.new(c.outputs['View Distance'],a.inputs[0]); l.new(a.outputs[0],e.inputs[0]); l.new(e.outputs[0],o.inputs[1]); lp=n.new('ShaderNodeLightPath'); k=n.new('ShaderNodeMath'); k.operation='SUBTRACT'; k.use_clamp=True; l.new(o.outputs[0],k.inputs[0]); l.new(lp.outputs['Is Diffuse Ray'],k.inputs[1])
    em=n.new('ShaderNodeEmission'); em.inputs[0].default_value=(*STAR['haze'],1); em.inputs[1].default_value=.55; mx=n.new('ShaderNodeMixShader'); l.new(k.outputs[0],mx.inputs[0]); l.new(sh,mx.inputs[1]); l.new(em.outputs[0],mx.inputs[2]); l.new(mx.outputs[0],n['Material Output'].inputs[0])
def mat(name,col=None,rough=.9):
    m=bpy.data.materials.new(name); m.use_nodes=True; b=m.node_tree.nodes['Principled BSDF']; b.inputs['Roughness'].default_value=rough
    if col: b.inputs['Base Color'].default_value=(*col,1)
    return m,b
def bump(m,b,scale,st,dist,detail=8):
    n,l=m.node_tree.nodes,m.node_tree.links; t=n.new('ShaderNodeTexNoise'); t.inputs['Scale'].default_value=scale; t.inputs['Detail'].default_value=detail; g=n.new('ShaderNodeNewGeometry'); l.new(g.outputs['Position'],t.inputs['Vector']); u=n.new('ShaderNodeBump'); u.inputs['Strength'].default_value=st; u.inputs['Distance'].default_value=dist; l.new(t.outputs[0],u.inputs['Height']); l.new(u.outputs[0],b.inputs['Normal']); return t
def mesh(name,v,f,m,col=None,smooth=True):
    me=bpy.data.meshes.new(name); v=np.asarray(v,'f4'); f=np.asarray(f,'i4'); k=f.shape[1]; me.vertices.add(len(v)); me.vertices.foreach_set('co',v.ravel()); me.loops.add(f.size); me.loops.foreach_set('vertex_index',f.ravel()); me.polygons.add(len(f)); me.polygons.foreach_set('loop_start',np.arange(0,f.size,k)); me.polygons.foreach_set('loop_total',np.full(len(f),k)); me.polygons.foreach_set('use_smooth',np.full(len(f),smooth)); me.update()
    if col is not None: a=me.color_attributes.new('Col','FLOAT_COLOR','POINT'); a.data.foreach_set('color',np.c_[col,np.ones(len(col))].astype('f4').ravel())
    me.materials.append(m); o=bpy.data.objects.new(name,me); return o
# terrain
i=np.arange((N-1)*(N-1)); r,c=np.divmod(i,N-1); a=r*N+c; F=np.c_[a,a+1,a+N+1,a+N]
nz=fbm(X/1.7,Y/1.7,5,80); nz2=fbm(X/6,Y/6,4,90)
rock=np.array([.17,.155,.14]); dark=np.array([.075,.07,.066]); grass=np.array([.045,.060,.022]); snow=np.array([.80,.83,.88]); sand=np.array([.16,.14,.11])
C=rock+(dark-rock)*sm(-.4,.5,nz)[...,None]; g=(1-sm(.55,1.0,slope+.25*nz))*(1-sm(4.5,7.5,H+1.2*nz2)); C=C+(grass-C)*g[...,None]; w=sm(6.5,9.5,H+1.6*nz2)*(1-sm(.85,1.35,slope+.2*nz)); C=C+(snow-C)*w[...,None]; q=(1-sm(.10,.35,H+.1*nz)); C=C+(sand-C)*q[...,None]
m,b=mat('ground'); n=m.node_tree.nodes.new('ShaderNodeVertexColor'); n.layer_name='Col'; m.node_tree.links.new(n.outputs[0],b.inputs['Base Color']); bump(m,b,3.5,.9,.22); haze(m.node_tree,b.outputs[0])
sc.collection.objects.link(mesh('ground',np.c_[X.ravel(),Y.ravel(),H.ravel()],F,m,C.reshape(-1,3)))
# lake
m,b=mat('water',(.006,.014,.018),.03); b.inputs['IOR'].default_value=1.33; t=bump(m,b,7,.05,.03,4); haze(m.node_tree,b.outputs[0]); sc.collection.objects.link(mesh('water',[[-80,-14,0],[80,-14,0],[80,90,0],[-80,90,0]],[[0,1,2,3]],m))
# conifers: trunk and drooping whorls of twigs
rng=np.random.default_rng(5); mt,bt=mat('needles',(.018,.032,.012),.8); haze(mt.node_tree,bt.outputs[0])
def tree(seed):
    q=np.random.default_rng(seed); V=[];T=[]
    def tri(a,b,c): k=len(V); V.extend([a,b,c]); T.append([k,k+1,k+2])
    for k in range(6): a0,a1=k*np.pi/3,(k+1)*np.pi/3; tri([.018*np.cos(a0),.018*np.sin(a0),0],[.018*np.cos(a1),.018*np.sin(a1),0],[0,0,.97])
    z=.08
    while z<.985:
        L=.19*(1-z)**.8*q.uniform(.75,1.15)+.008; nb=q.integers(7,11); ph=q.uniform(0,6)
        for j in range(nb):
            an=ph+j*2*np.pi/nb+q.uniform(-.25,.25); l=L*q.uniform(.7,1.12); d=np.array([np.cos(an),np.sin(an),0]); s=np.array([-d[1],d[0],0]); ns=9
            for k in range(ns):
                u=(k+.5)/ns; p=np.array([0,0,z])+d*l*u+np.array([0,0,-.42*l*u*u-.05*l]); wd=l*.36*(1-u*.75)
                for sg in (-1,1): tip=p+s*sg*wd+d*l*.16+np.array([0,0,-.10*l]); tri(p-d*l*.055,p+d*l*.055,tip)
            tri(d*l*.8+[0,0,z-.30*l]-s*.03*l,d*l*.8+[0,0,z-.30*l]+s*.03*l,d*l*1.06+[0,0,z-.52*l])
        z+=.030*(1.15-z*.55)
    return mesh('tree%d'%seed,V,T,mt,smooth=False).data
TR=[tree(k) for k in range(5)]
def plant(x,y,h):
    ix=int((x+S/2)/S*(N-1)); iy=int((y+12)/S*(N-1))
    if not(0<=ix<N and 0<=iy<N): return
    z=H[iy,ix]; o=bpy.data.objects.new('t',TR[rng.integers(5)]); o.location=(x,y,z-.01); o.scale=(h*rng.uniform(.85,1.2),)*2+(h,); o.rotation_euler=(rng.normal(0,.03),rng.normal(0,.03),rng.uniform(0,6)); sc.collection.objects.link(o)
k=0; dens=fbm(X/5,Y/5,4,70)
while k<9000:
    y=rng.uniform(4,75)**1.0; x=rng.uniform(-1,1)*(y*.75+4); ix=int((x+S/2)/S*(N-1)); iy=int((y+12)/S*(N-1)); h=H[iy,ix]
    if h<.22 or h>4.6+dens[iy,ix]*2 or slope[iy,ix]>1.05 or dens[iy,ix]<-.35: continue
    plant(x,y,rng.uniform(.13,.27)); k+=1
CAMZ=.10
for sx in (-1,1): # dark trees framing the view, on the near banks
    for j in range(26): y=rng.uniform(2.0,4.6); plant(sx*((y-1.2)*rng.uniform(.60,.92)),y,rng.uniform(.20,.34))
# shore stones
mr_,br=mat('stone',(.12,.11,.10)); bump(mr_,br,60,.6,.01); st=[]
for k in range(4):
    bpy.ops.mesh.primitive_ico_sphere_add(subdivisions=3,radius=1); q=bpy.context.object; v=q.data.vertices; co=np.array([p.co for p in v]); co*=1+.35*np.array([[math.sin(3.1*p[0]+k)*math.cos(2.7*p[1]+k*2)+.5*math.sin(6*p[2]+k)] for p in co]); co[:,2]*=.55; v.foreach_set('co',co.astype('f4').ravel()); q.data.materials.append(mr_); st.append(q.data); bpy.data.objects.remove(q)
for k in range(5000):
    y=1.25+rng.uniform(0,1)**2*2.5; x=(y-1.2)*rng.uniform(-1.1,1.1); z=H[int((y+12)/S*(N-1)),int((x+S/2)/S*(N-1))]
    if z<-.03: continue
    o=bpy.data.objects.new('s',st[k%4]); o.location=(x,y,z); o.scale=(.0012+.010*rng.uniform()**6,)*3; o.rotation_euler=(0,0,rng.uniform(0,6)); sc.collection.objects.link(o)
# star
el,az,an=(math.radians(STAR[k]) for k in ('el','az','ang')); D=4000.; d=np.array([math.sin(az)*math.cos(el),math.cos(az)*math.cos(el),math.sin(el)])
bpy.ops.mesh.primitive_uv_sphere_add(segments=256,ring_count=128,radius=D*math.sin(an/2),location=d*D); o=bpy.context.object; bpy.ops.object.shade_smooth(); m=bpy.data.materials.new('star'); m.use_nodes=True; nt=m.node_tree; nd,l=nt.nodes,nt.links; em=nd.new('ShaderNodeEmission'); l.new(em.outputs[0],nd['Material Output'].inputs[0]); o.data.materials.append(m); sm_e=STAR['e']
if mode=='sun': em.inputs[0].default_value=(*STAR['col'],1); em.inputs[1].default_value=400
else:
    tc=nd.new('ShaderNodeTexCoord'); no=nd.new('ShaderNodeTexNoise'); no.inputs['Scale'].default_value=16; no.inputs['Detail'].default_value=12; no.inputs['Roughness'].default_value=.62; no.inputs['Distortion'].default_value=.35; l.new(tc.outputs['Generated'],no.inputs[0]); cr=nd.new('ShaderNodeValToRGB'); e=cr.color_ramp.elements; e[0].position=.33; e[0].color=(.50,.05,.004,1); e[1].position=.66; e[1].color=(1,.34,.05,1); l.new(no.outputs[0],cr.inputs[0])
    lw=nd.new('ShaderNodeLayerWeight'); lw.inputs[0].default_value=.35; mr=nd.new('ShaderNodeMapRange'); mr.inputs[1].default_value=0; mr.inputs[2].default_value=1; mr.inputs[3].default_value=.80; mr.inputs[4].default_value=.30; l.new(lw.outputs['Facing'],mr.inputs[0]); l.new(cr.outputs[0],em.inputs[0]); l.new(mr.outputs[0],em.inputs[1])
# sky
w=bpy.data.worlds.new('w'); sc.world=w; w.use_nodes=True; nd,l=w.node_tree.nodes,w.node_tree.links; bg=nd['Background']; tc=nd.new('ShaderNodeTexCoord'); sp=nd.new('ShaderNodeSeparateXYZ'); l.new(tc.outputs['Generated'],sp.inputs[0]); cr=nd.new('ShaderNodeValToRGB'); l.new(sp.outputs[2],cr.inputs[0]); e=cr.color_ramp.elements
P={'sun':[(0,(.50,.62,.76)),(.18,(.26,.44,.74)),(.6,(.07,.17,.46))],'giant':[(0,(.60,.19,.055)),(.22,(.34,.085,.028)),(.7,(.09,.018,.012))]}[mode]
e[0].position=P[0][0]; e[0].color=(*P[0][1],1); e[1].position=P[2][0]; e[1].color=(*P[2][1],1); q=e.new(P[1][0]); q.color=(*P[1][1],1); 
dp=nd.new('ShaderNodeVectorMath'); dp.operation='DOT_PRODUCT'; dp.inputs[1].default_value=d; l.new(tc.outputs['Generated'],dp.inputs[0]); ac=nd.new('ShaderNodeMath'); ac.operation='ARCCOSINE'; l.new(dp.outputs['Value'],ac.inputs[0]); sb=nd.new('ShaderNodeMath'); sb.operation='SUBTRACT'; sb.inputs[1].default_value=an/2; l.new(ac.outputs[0],sb.inputs[0]); dv=nd.new('ShaderNodeMath'); dv.operation='DIVIDE'; dv.inputs[1].default_value=-(.16 if mode=='sun' else .13); l.new(sb.outputs[0],dv.inputs[0]); ex=nd.new('ShaderNodeMath'); ex.operation='EXPONENT'; l.new(dv.outputs[0],ex.inputs[0])
mx=nd.new('ShaderNodeMixRGB'); mx.blend_type='ADD'; mx.use_clamp=False; l.new(ex.outputs[0],mx.inputs[0]); l.new(cr.outputs[0],mx.inputs[1]); mx.inputs[2].default_value=((1.6,1.4,1.05,1) if mode=='sun' else (.75,.17,.03,1)); l.new(mx.outputs[0],bg.inputs[0]); bg.inputs[1].default_value=.8
# key light (same direction as the star, softness = its size)
bpy.ops.object.light_add(type='SUN'); L=bpy.context.object; L.data.energy=STAR['e'] if mode=='sun' else 5.0; L.data.color=STAR['col']; L.data.angle=an
from mathutils import Vector
L.rotation_euler=Vector(-d).to_track_quat('-Z','Y').to_euler(); o.visible_diffuse=False
if mode=='sun': o.visible_glossy=True
g0=H[int((1.2+12)/S*(N-1)),N//2]; bpy.ops.object.camera_add(location=(0,1.2,max(g0,0)+.045)); cam=bpy.context.object; sc.camera=cam; cam.data.lens=24; cam.data.clip_end=20000; cam.data.clip_start=.01; cam.rotation_euler=(math.radians(97),0,0)
bpy.ops.object.select_all(action='DESELECT')
sc.render.engine='CYCLES'; sc.cycles.samples=spp; sc.cycles.use_denoising=True; sc.cycles.max_bounces=5; sc.cycles.sample_clamp_indirect=6; sc.render.resolution_x=1920; sc.render.resolution_y=1080; sc.render.resolution_percentage=pct; sc.view_settings.view_transform='AgX'; sc.view_settings.look='AgX - Medium High Contrast'; sc.view_settings.exposure=0.3 if mode=='sun' else .4
sc.render.filepath=os.path.abspath(out); t=time.time(); bpy.ops.render.render(write_still=True); print('RENDER',time.time()-t,'terrain',H.min(),H.max(),'cam ground',H[int((1.2+12)/S*(N-1)),N//2])
