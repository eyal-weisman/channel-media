"""Kitchen part of "What If a Teaspoon of Neutron Star Landed on Earth?" (Blender/Cycles through the bpy module).
kitchen.py <assets dir> <out dir> <res percent> <samples> <f0> <f1> [step]   (30 fps; 1 unit = 1 cm)
Everything on the table is a rigid body pulled by a 1/r^2 field centred on the spoon. Table-top gravity is left out on purpose:
the shot is slowed about 100x, and in that slow motion Earth's own pull is invisible."""
import bpy,sys,math,random,bmesh,os
from mathutils import Vector,Matrix,noise
A,OUT,PCT,SPP,F0,F1=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]),int(sys.argv[5]),int(sys.argv[6]); STEP=int(sys.argv[7]) if len(sys.argv)>7 else 1
random.seed(7); END=250; TPULL=15; TREL=208; C=Vector((0,0,1.55))
bpy.ops.wm.read_factory_settings(use_empty=True); sc=bpy.context.scene; col=sc.collection
# ---------- materials
def mat(name,**k):
    m=bpy.data.materials.new(name); m.use_nodes=True; b=m.node_tree.nodes['Principled BSDF']
    for a,v in k.items(): b.inputs[a.replace('_',' ')].default_value=v
    return m,m.node_tree,b
def tex(nt,path,vec,data=False):
    n=nt.nodes.new('ShaderNodeTexImage'); n.image=bpy.data.images.load(path); n.projection='BOX'; n.projection_blend=.2
    if data: n.image.colorspace_settings.name='Non-Color'
    nt.links.new(vec,n.inputs['Vector']); return n
def coords(nt,scale,rot=(0,0,0)):
    c=nt.nodes.new('ShaderNodeTexCoord'); m=nt.nodes.new('ShaderNodeMapping'); m.inputs['Scale'].default_value=(scale,)*3; m.inputs['Rotation'].default_value=rot; nt.links.new(c.outputs['Object'],m.inputs['Vector']); return m.outputs['Vector']
def bump(nt,b,scale,strength,dist=.02,detail=6,prev=None):
    v=coords(nt,1); n=nt.nodes.new('ShaderNodeTexNoise'); n.inputs['Scale'].default_value=scale; n.inputs['Detail'].default_value=detail; nt.links.new(v,n.inputs['Vector'])
    u=nt.nodes.new('ShaderNodeBump'); u.inputs['Strength'].default_value=strength; u.inputs['Distance'].default_value=dist; nt.links.new(n.outputs['Fac'],u.inputs['Height'])
    if prev: nt.links.new(prev,u.inputs['Normal'])
    nt.links.new(u.outputs['Normal'],b.inputs['Normal']); return n
wood,nt,b=mat('wood',Specular_IOR_Level=.45); v=coords(nt,1/46); d=A+'/Wood027_2K-JPG/Wood027_2K_'
t=tex(nt,d+'Color.jpg',v); g=nt.nodes.new('ShaderNodeHueSaturation'); g.inputs['Value'].default_value=1.35; g.inputs['Saturation'].default_value=.86; nt.links.new(t.outputs[0],g.inputs['Color']); nt.links.new(g.outputs[0],b.inputs['Base Color'])
r=tex(nt,d+'Roughness.jpg',v,True); mr=nt.nodes.new('ShaderNodeMapRange'); mr.inputs['To Min'].default_value=.22; mr.inputs['To Max'].default_value=.62; nt.links.new(r.outputs[0],mr.inputs['Value']); nt.links.new(mr.outputs[0],b.inputs['Roughness'])
nm=tex(nt,d+'Normal.jpg',v,True); nn=nt.nodes.new('ShaderNodeNormalMap'); nn.inputs['Strength'].default_value=.9; nt.links.new(nm.outputs[0],nn.inputs['Color']); nt.links.new(nn.outputs[0],b.inputs['Normal'])
steel,nt,b=mat('steel',Base_Color=(.78,.77,.75,1),Metallic=1,Roughness=.13); n=bump(nt,b,60,.02,.01)
r=nt.nodes.new('ShaderNodeTexNoise'); r.inputs['Scale'].default_value=1.2; r.inputs['Detail'].default_value=8; mr=nt.nodes.new('ShaderNodeMapRange'); mr.inputs['To Min'].default_value=.06; mr.inputs['To Max'].default_value=.26; nt.links.new(r.outputs[0],mr.inputs[0]); nt.links.new(mr.outputs[0],b.inputs['Roughness'])
cer,nt,b=mat('ceramic',Base_Color=(.80,.77,.71,1),Roughness=.18,Coat_Weight=.5,Coat_Roughness=.05); bump(nt,b,.8,.12,.05,3)
blue,nt,b=mat('blue',Base_Color=(.035,.10,.17,1),Roughness=.22,Coat_Weight=.6); bump(nt,b,.8,.12,.05,3)
sugar,nt,b=mat('sugar',Base_Color=(.93,.92,.90,1),Roughness=.6,Subsurface_Weight=.5,Subsurface_Scale=.25); b.inputs['Subsurface Radius'].default_value=(1,.9,.8); bump(nt,b,16,1.0,.09,3)
bean,nt,b=mat('bean',Base_Color=(.050,.020,.009,1),Roughness=.32); bump(nt,b,4,.4,.06,5)
glass,nt,b=mat('glass',Base_Color=(1,1,1,1),Roughness=0,IOR=1.47,Transmission_Weight=1)
apple,nt,b=mat('apple',Roughness=.25,Coat_Weight=.3); v=coords(nt,1); no=nt.nodes.new('ShaderNodeTexNoise'); no.inputs['Scale'].default_value=.55; no.inputs['Detail'].default_value=9; no.inputs['Distortion'].default_value=.4; cr=nt.nodes.new('ShaderNodeValToRGB'); cr.color_ramp.elements[0].position=.33; cr.color_ramp.elements[0].color=(.34,.010,.010,1); cr.color_ramp.elements[1].position=.75; cr.color_ramp.elements[1].color=(.52,.10,.03,1); mp=nt.nodes.new('ShaderNodeMapping'); mp.inputs['Scale'].default_value=(3,3,.5); nt.links.new(v,mp.inputs[0]); nt.links.new(mp.outputs[0],no.inputs['Vector']); nt.links.new(no.outputs[0],cr.inputs[0]); nt.links.new(cr.outputs[0],b.inputs['Base Color'])
wall,nt,b=mat('wall',Base_Color=(.42,.40,.36,1),Roughness=.9); bump(nt,b,.5,.3,.2)
frame_,nt,b=mat('frame',Base_Color=(.62,.60,.56,1),Roughness=.45)
star,nt,b=mat('star',Base_Color=(.004,.006,.012,1),Metallic=0,Roughness=.03,Coat_Weight=1); starB=b
no=nt.nodes.new('ShaderNodeTexNoise'); no.noise_dimensions='4D'; no.inputs['Scale'].default_value=2.6; no.inputs['Detail'].default_value=10; no.inputs['Roughness'].default_value=.62; no.inputs['Distortion'].default_value=1.2; no.inputs['W'].default_value=0; no.inputs['W'].keyframe_insert('default_value',frame=0); no.inputs['W'].default_value=1.6; no.inputs['W'].keyframe_insert('default_value',frame=END)
cr=nt.nodes.new('ShaderNodeValToRGB'); cr.color_ramp.elements[0].position=.34; cr.color_ramp.elements[0].color=(.002,.018,.26,1); cr.color_ramp.elements[1].position=.80; cr.color_ramp.elements[1].color=(.30,.66,1,1); nt.links.new(v if False else coords(nt,1),no.inputs['Vector']); lw=nt.nodes.new('ShaderNodeLayerWeight'); lw.inputs['Blend'].default_value=.45; mm=nt.nodes.new('ShaderNodeMath'); mm.operation='MULTIPLY_ADD'; mm.inputs[1].default_value=-.75; mm.inputs[2].default_value=.34; nt.links.new(lw.outputs['Facing'],mm.inputs[0]); ad=nt.nodes.new('ShaderNodeMath'); nt.links.new(mm.outputs[0],ad.inputs[0]); nt.links.new(no.outputs[0],ad.inputs[1]); nt.links.new(ad.outputs[0],cr.inputs[0]); nt.links.new(cr.outputs[0],b.inputs['Emission Color'])
# ---------- mesh helpers
def obj(name,me,m,smooth=True,sub=0):
    o=bpy.data.objects.new(name,me); col.objects.link(o); me.materials.append(m)
    if smooth: me.polygons.foreach_set('use_smooth',[True]*len(me.polygons))
    if sub: s=o.modifiers.new('s','SUBSURF'); s.levels=1; s.render_levels=sub
    return o
def pyd(name,v,f): me=bpy.data.meshes.new(name); me.from_pydata(v,[],f); me.validate(); me.update(); return me
def lathe(name,prof,n=64):
    v=[(r*math.cos(2*math.pi*i/n),r*math.sin(2*math.pi*i/n),z) for r,z in prof for i in range(n)]; f=[(j*n+i,j*n+(i+1)%n,(j+1)*n+(i+1)%n,(j+1)*n+i) for j in range(len(prof)-1) for i in range(n)]
    me=pyd(name,v,f); bm=bmesh.new(); bm.from_mesh(me); bmesh.ops.remove_doubles(bm,verts=bm.verts,dist=.0005); bmesh.ops.recalc_face_normals(bm,faces=bm.faces); bm.to_mesh(me); bm.free(); return me
def box(name,sx,sy,sz,bev=0,seg=3):
    bm=bmesh.new(); bmesh.ops.create_cube(bm,size=1); bmesh.ops.scale(bm,vec=(sx,sy,sz),verts=bm.verts)
    if bev: bmesh.ops.bevel(bm,geom=bm.edges[:]+bm.verts[:],offset=bev,segments=seg,profile=.5,affect='EDGES')
    me=bpy.data.meshes.new(name); bm.to_mesh(me); bm.free(); return me
ss=lambda a,b,x:(lambda q:q*q*(3-2*q))(min(1,max(0,(x-a)/(b-a))))
# ---------- table and room
tb=obj('table',box('table',190,95,4,.6),wood,False); tb.location=(8,14,-2)
for x,w in ((-78,60),(82,66)): o=obj('wall',box('w',w,6,230),wall,False); o.location=(x,112,60)
o=obj('wall',box('w',240,6,60),wall,False); o.location=(0,110.5,-28); o=obj('wall',box('w',240,6,60),wall,False); o.location=(0,112,128)
for x in (-48,1,50): o=obj('fr',box('f',3.2,5,110,.4),frame_,False); o.location=(x,109,50)
for z in (3,52,98): o=obj('fr',box('f',100,5,3.2,.4),frame_,False); o.location=(1,109,z)
o=obj('sill',box('sill',112,16,3,.4),frame_,False); o.location=(1,104,2)
# ---------- spoon
def spoon():
    nx,ny=64,16; v=[]; f=[]
    for i in range(nx+1):
        x=-2.45+15.6*(i/nx)**1.25; bw=1.55*math.sqrt(max(0,1-(x/2.45)**2)) if x<2.45 else 0; hw=.30+.42*ss(5,12.5,x)-.5*max(0,(x-12.4)/.75)**2; hw=max(.05,hw); w=max(bw,hw*ss(.8,2.6,x)) if x>-2.44 else .02
        base=1.45*ss(1.4,5.2,x)-1.2*ss(6.5,13.2,x); dep=.80*max(0,1-(x/2.45)**2)**.8 if x<2.45 else 0
        for j in range(ny+1):
            y=j/ny*2-1; z=.95*(1-ss(2.6,6,x))+base*.9-dep*max(0,1-y*y)**.75+.10*(1-y*y)*ss(3,6,x); v.append((x,y*w,z))
    for i in range(nx):
        for j in range(ny): a=i*(ny+1)+j; f.append((a,a+1,a+ny+2,a+ny+1))
    me=pyd('spoon',v,f); o=obj('spoon',me,steel,True); m=o.modifiers.new('t','SOLIDIFY'); m.thickness=.13; m.offset=-1; s=o.modifiers.new('s','SUBSURF'); s.levels=1; s.render_levels=2; return o
sp=spoon(); sp.location=(0,0,.02)
bm=bmesh.new(); bmesh.ops.create_icosphere(bm,subdivisions=6,radius=1)
for q in bm.verts:
    z=q.co.z; q.co.x*=2.12; q.co.y*=1.34; q.co.z=z*(.95 if z>0 else .55)
    if z>0: q.co.z+=.10*noise.noise(q.co*.9)*z
me=bpy.data.meshes.new('star'); bm.to_mesh(me); bm.free(); st=obj('star',me,star); st.location=(0,0,.88)
# ---------- things on the table
dyn=[]
def place(o,x,y,z,rot=0,shape='CONVEX_HULL',mass=1,tilt=(0,0)): o.location=(x,y,z); o.rotation_euler=(tilt[0],tilt[1],rot); dyn.append((o,shape,mass)); return o
def mugmesh(n=72):
    return lathe('mug',[(0,.0),(2.7,.0),(3.0,.12),(3.35,.6),(3.75,2.5),(3.9,5),(3.98,7.4),(3.92,7.55),(3.78,7.5),(3.66,7.2),(3.55,5),(3.40,2.6),(3.0,.95),(2.4,.62),(0,.58)],n)
def handle():
    v=[];f=[];n=20;m=10
    for i in range(n+1):
        a=-1.75+3.5*i/n; cx=3.62+2.25*math.cos(a)*1.0; cz=3.95+2.1*math.sin(a)
        nx_,nz_=math.cos(a),math.sin(a)
        for j in range(m): b_=2*math.pi*j/m; r1,r2=.33,.55; v.append((cx+nx_*r1*math.cos(b_),r2*math.sin(b_),cz+nz_*r1*math.cos(b_)))
    for i in range(n):
        for j in range(m): f.append((i*m+j,i*m+(j+1)%m,(i+1)*m+(j+1)%m,(i+1)*m+j))
    return pyd('handle',v,f)
def join(a,b): bm=bmesh.new(); bm.from_mesh(a); bm.from_mesh(b); me=bpy.data.meshes.new('j'); bm.to_mesh(me); bm.free(); return me
mug=place(obj('mug',join(mugmesh(),handle()),blue,True,1),-11.5,15.5,.02,2.4)
cup=place(obj('cup',lathe('cup',[(0,0),(1.9,0),(2.1,.15),(2.2,.4),(3.2,1.6),(3.9,3.2),(4.25,5.0),(4.2,5.12),(4.08,5.0),(3.7,3.3),(3.0,1.85),(2.0,.85),(0,.6)]),cer,True,1),12.5,20,.02,.5)
tum=place(obj('tumbler',lathe('tum',[(0,0),(2.75,0),(2.95,.15),(3.05,.5),(3.45,9.6),(3.40,9.72),(3.30,9.6),(2.92,1.3),(2.6,1.05),(0,1.0)]),glass,True,1),2.8,27,.02)
def applemesh():
    pr=[]; 
    for i in range(33): t=math.pi*i/32; r=3.75*math.sin(t)*(1+.10*math.cos(t)); z=3.35*math.cos(t)*1.0-1.15*math.exp(-(t/.33)**2)+.6*math.exp(-((math.pi-t)/.28)**2); pr.append((max(r,0),z))
    me=lathe('apple',pr,48)
    for q in me.vertices: a=math.atan2(q.co.y,q.co.x); k=1+.018*math.cos(5*a)*(1-q.co.z/4)+.02*math.sin(a+1); q.co.x*=k; q.co.y*=k
    return me
ap=obj('apple',applemesh(),apple,True,1); 
stem=obj('stem',lathe('stem',[(0,0),(.13,0),(.12,1.2),(.17,1.9),(0,1.95)],10),bean); stem.parent=ap; stem.location=(.05,0,2.0); stem.rotation_euler=(.2,.15,0)
place(ap,-17.5,4.0,3.28,.6)
def forkmesh():
    v=[];f=[]
    def strip(pts,w,th=.16):
        b0=len(v)
        for (x,y,z),ww in zip(pts,w): v.extend([(x,y-ww,z),(x,y+ww,z),(x,y+ww,z+th),(x,y-ww,z+th)])
        for i in range(len(pts)-1):
            for j in range(4): f.append((b0+4*i+j,b0+4*i+(j+1)%4,b0+4*i+4+(j+1)%4,b0+4*i+4+j))
        f.append((b0,b0+1,b0+2,b0+3)); e=b0+4*(len(pts)-1); f.append((e+3,e+2,e+1,e))
    zc=lambda x:.12+.9*math.exp(-((x-5.2)/2.6)**2)+.35*math.exp(-(x/1.3)**2)
    xs=[4.2+13.5*i/22 for i in range(23)]; strip([(x,0,zc(x)) for x in xs],[.34+.45*ss(9,17,x) for x in xs])
    xs=[2.9+1.7*i/6 for i in range(7)]; strip([(x,0,zc(x)) for x in xs],[1.12-.72*ss(3.2,4.6,x) for x in xs])
    for y in (-.93,-.31,.31,.93): xs=[-.6+3.7*i/10 for i in range(11)]; strip([(x,y,zc(x)*.8+.1) for x in xs],[.07+.10*ss(-.6,.6,x) for x in xs],.13)
    return pyd('fork',v,f)
fk=obj('fork',forkmesh(),steel,True); m=fk.modifiers.new('b','BEVEL'); m.width=.05; m.segments=3; place(fk,9.5,-3.6,.03,.62)
for i,(x,y,r,z) in enumerate([(-6.2,4.8,.3,0),(-7.9,3.6,1.1,0),(-6.9,6.7,.8,0),(-7.1,5.0,.5,1.62),(5.6,7.2,.2,0),(7.4,8.3,.9,0),(-4.4,9.8,.4,0),(-3.0,-5.6,.7,0),(-9.6,-2.2,.1,0),(4.4,12.3,1.2,0),(1.2,10.8,.35,0),(9.4,5.0,.6,0)]):
    me=box('sugar',1.6,1.6,1.6,.16,3)
    for q in me.vertices: q.co+=noise.noise_vector(q.co*2.3+Vector((i*3,0,0)))*.05
    place(obj(f'sug{i}',me,sugar,True,2),x,y,.81+z,r)
def beanmesh():
    bm=bmesh.new(); bmesh.ops.create_uvsphere(bm,u_segments=20,v_segments=14,radius=1)
    for q in bm.verts:
        x,y,z=q.co; q.co=Vector((x*.62,y*.43,z*.30 if z>0 else z*.17)); 
        if z<0: q.co.z+=.10*math.exp(-(y/.16)**2)*(1-x*x)
    me=bpy.data.meshes.new('bean'); bm.to_mesh(me); bm.free(); return me
bmz=beanmesh(); k=0
while k<46:
    a=random.uniform(0,2*math.pi); r=random.uniform(4.2,17); x,y=r*math.cos(a)*1.05,r*math.sin(a)*.9+2
    if abs(y)<1.6 and x>0: continue
    if any((Vector((x,y,0))-Vector((o.location.x,o.location.y,0))).length<(4.6 if o.name[:3] in('mug','cup','tum','app') else 1.5) for o,_,_ in dyn): continue
    if any(abs((x-9.5)*math.sin(.62)-(y+3.6)*math.cos(.62))<1.4 for _ in (0,)) and x>8: continue
    o=obj(f'bean{k}',bmz.copy() if k==0 else bmz,bean); bmz=o.data; up=random.random()<.5; place(o,x,y,.31 if up else .19,random.uniform(0,6),tilt=(math.pi if up else 0,0)); k+=1
# ---------- physics (pybullet): every body feels GM/r^2 toward the spoon; crockery breaks into Voronoi shards on impact
import pybullet as P, json, numpy as np
from scipy.spatial import ConvexHull
sc.render.fps=30; sc.frame_start=0; sc.frame_end=END
bpy.context.view_layer.update()
def recenter(o):
    vs=np.array([q.co for q in o.data.vertices]); h=ConvexHull(vs); c=Vector(vs[h.vertices].mean(0)); o.data.transform(Matrix.Translation(-c)); o.location=o.matrix_world@c
    for ch in o.children: ch.location-=c
    return h.volume
def hullpts(me,k=60):
    vs=np.array([q.co for q in me.vertices]); vs=vs[ConvexHull(vs).vertices]
    if len(vs)>k: vs=vs[np.linspace(0,len(vs)-1,k).astype(int)]
    return vs.tolist()
def shards(o,n,seed):
    rn=random.Random(seed); vs=[q.co.copy() for q in o.data.vertices]; pts=[vs[rn.randrange(len(vs))]+Vector([rn.uniform(-.3,.3) for _ in range(3)]) for _ in range(n)]; out=[]
    for i,a_ in enumerate(pts):
        bm=bmesh.new(); bm.from_mesh(o.data)
        for j,b_ in enumerate(pts):
            if i==j: continue
            mid=(a_+b_)/2; no=(b_-a_).normalized(); g_=bmesh.ops.bisect_plane(bm,geom=bm.verts[:]+bm.edges[:]+bm.faces[:],plane_co=mid,plane_no=no,clear_outer=True); ed=[q for q in g_['geom_cut'] if isinstance(q,bmesh.types.BMEdge)]
            if ed:
                r_=bmesh.ops.triangle_fill(bm,use_beauty=True,use_dissolve=False,edges=ed)
                for q in r_['geom']:
                    if isinstance(q,bmesh.types.BMFace): q.smooth=False
            if not bm.verts: break
        if len(bm.verts)>8:
            me=bpy.data.meshes.new('sh'); bm.to_mesh(me); [me.materials.append(m_) for m_ in o.data.materials]; q=bpy.data.objects.new(f'{o.name}_sh{i}',me); col.objects.link(q)
            try: vol=ConvexHull(np.array([k.co for k in me.vertices])).volume
            except Exception: vol=0
            if vol>.02: q.matrix_world=o.matrix_world.copy(); out.append(q)
            else: bpy.data.objects.remove(q)
        bm.free()
    return out
P.connect(P.DIRECT); P.setGravity(0,0,0); P.setPhysicsEngineParameter(numSolverIterations=60)
def lowest(o): return min((o.matrix_world@q.co).z for q in o.data.vertices)
stat=[P.createMultiBody(0,P.createCollisionShape(P.GEOM_BOX,halfExtents=[95,47,2]),basePosition=[8,14,-2]),P.createMultiBody(0,P.createCollisionShape(P.GEOM_MESH,vertices=[[q.co.x,q.co.y,q.co.z] for q in me_.vertices][::6] if False else hullpts(st.data)),basePosition=list(st.location))]
for x0,x1 in ((-2.4,2.4),(2.4,5),(5,9),(9,13)): # spoon as four hulls
    vs=[[q.co.x,q.co.y,q.co.z] for q in sp.data.vertices if x0-.3<=q.co.x<=x1+.3]; stat.append(P.createMultiBody(0,P.createCollisionShape(P.GEOM_MESH,vertices=vs[::max(1,len(vs)//60)]),basePosition=list(sp.location)))
for q in stat: P.changeDynamics(q,-1,lateralFriction=.9,restitution=.05)
bod={}; brk={'mug':(24,.02),'cup':(24,.02),'tumbler':(30,.02)}
def body(o,vol,vel=(0,0,0),ang=(0,0,0)):
    q=o.matrix_world.to_quaternion(); i=P.createMultiBody(max(vol,.05),P.createCollisionShape(P.GEOM_MESH,vertices=hullpts(o.data)),basePosition=list(o.matrix_world.translation),baseOrientation=[q.x,q.y,q.z,q.w]); P.resetBaseVelocity(i,list(vel),list(ang)); P.changeDynamics(i,-1,lateralFriction=.30,restitution=.10,rollingFriction=.0,linearDamping=0,angularDamping=.02,contactProcessingThreshold=0); bod[o.name]=(i,vol); return i
for o,_,m in dyn:
    vol=recenter(o); bpy.context.view_layer.update(); z=lowest(o)
    if not o.name=='sug3': o.location.z+=.025-z
    else: o.location.z+=.09
    bpy.context.view_layer.update(); body(o,vol)
SH={n:shards(bpy.data.objects[n],k,i+3) for i,(n,(k,_)) in enumerate(brk.items())}
for l in SH.values():
    for q in l: recenter(q)
bpy.context.view_layer.update()
REL={n:[(q,bpy.data.objects[n].matrix_world.inverted()@q.matrix_world) for q in l] for n,l in SH.items()}
GM=float(os.environ.get('GM','1500')); SUB=24; P.setTimeStep(1/30/SUB); rec={o.name:{} for o,_,_ in dyn}; brokeat={}
def grab(f):
    for n,(i,_) in bod.items(): rec.setdefault(n,{})[f]=P.getBasePositionAndOrientation(i)
for f in range(END+1):
    grab(f); g=GM*ss(TPULL,TPULL+22,f)*(1-ss(TREL-6,TREL,f))-GM*3.2*ss(TREL,TREL+14,f)
    for k in range(SUB):
        for n,(i,vol) in list(bod.items()):
            pos,qt=P.getBasePositionAndOrientation(i); m=max(vol,.05)
            pts=[(pos,1)] if n!='fork' else [(P.multiplyTransforms(pos,qt,[dx,0,0],[0,0,0,1])[0],.5) for dx in (-5,5)]
            for pp,wt in pts:
                d=C-Vector(pp); r=max(d.length,2.2); P.applyExternalForce(i,-1,list(d.normalized()*(g*m*wt/r**2)),list(pp),P.WORLD_FRAME)
            if n in brk:
                hit=[c for c in P.getContactPoints(i) if c[2]!=stat[0] and c[9]>0]
                v,w_=P.getBaseVelocity(i)
                if hit and (Vector(v).length>3.0 or sum(c[9] for c in hit)>m*g/40): # breaks: swap in the shards with the same motion
                    M=Matrix.Translation(pos)@Matrix.Rotation(0,4,'X'); from mathutils import Quaternion; M=Matrix.Translation(pos)@Quaternion((qt[3],qt[0],qt[1],qt[2])).to_matrix().to_4x4(); P.removeBody(i); del bod[n]; brokeat[n]=f+1
                    for q,rl in REL[n]:
                        q.matrix_world=M@rl; bpy.context.view_layer.update(); r_=q.matrix_world.translation-Vector(pos); body(q,ConvexHull(np.array([k_.co for k_ in q.data.vertices])).volume*.35,Vector(v)+Vector(w_).cross(r_)+r_*.25,w_)
        P.stepSimulation()
print('breaks at',brokeat,flush=True)
prev={}
for n,fr in rec.items():
    o=bpy.data.objects[n]; o.rotation_mode='QUATERNION'; fs=sorted(fr); last=None
    for f in fs:
        pos,q=fr[f]; q=(q[3],q[0],q[1],q[2])
        if last and sum(a_*b_ for a_,b_ in zip(q,last))<0: q=tuple(-a_ for a_ in q)
        last=q; o.location=pos; o.rotation_quaternion=q; o.keyframe_insert('location',frame=f); o.keyframe_insert('rotation_quaternion',frame=f)
def vis(o,f,h): o.hide_render=h; o.keyframe_insert('hide_render',frame=f)
for n,l in SH.items():
    k=brokeat.get(n)
    if k is None: 
        for q in l: q.hide_render=True
        continue
    vis(bpy.data.objects[n],0,False); vis(bpy.data.objects[n],k,True)
    for q in l: vis(q,0,True); vis(q,k,False)
# ---------- light, camera
w=bpy.data.worlds.new('w'); sc.world=w; w.use_nodes=True; nt=w.node_tree; en=nt.nodes.new('ShaderNodeTexEnvironment'); en.image=bpy.data.images.load(A+'/hdris/autumn_hockey_2k.hdr'); mp=nt.nodes.new('ShaderNodeMapping'); tc=nt.nodes.new('ShaderNodeTexCoord'); mp.inputs['Rotation'].default_value=(0,0,math.radians(float(os.environ.get('HDR','100')))); nt.links.new(tc.outputs['Generated'],mp.inputs[0]); nt.links.new(mp.outputs[0],en.inputs[0]); nt.links.new(en.outputs[0],nt.nodes['Background'].inputs[0]); lp=nt.nodes.new('ShaderNodeLightPath'); mr=nt.nodes.new('ShaderNodeMapRange'); mr.inputs['To Min'].default_value=.16; mr.inputs['To Max'].default_value=.42; nt.links.new(lp.outputs['Is Camera Ray'],mr.inputs[0]); nt.links.new(mr.outputs[0],nt.nodes['Background'].inputs[1])
def area(loc,size,energy,colr,target=(0,6,0)):
    l=bpy.data.lights.new('a','AREA'); l.shape='RECTANGLE'; l.size,l.size_y=size; l.energy=energy; l.color=colr; o=bpy.data.objects.new('a',l); col.objects.link(o); o.location=loc; o.rotation_euler=(Vector(target)-Vector(loc)).to_track_quat('-Z','Y').to_euler(); return o
area((-62,96,58),(26,40),150000,(1,.80,.58)); area((80,-30,70),(60,60),4500,(.70,.82,1))
pl=bpy.data.lights.new('core','POINT'); pl.color=(.62,.80,1); pl.shadow_soft_size=.7; po=bpy.data.objects.new('core',pl); col.objects.link(po); po.location=(0,0,1.45); po.visible_camera=False; st.visible_shadow=False
def glow(fr,em,pw):
    starB.inputs['Emission Strength'].default_value=em; starB.inputs['Emission Strength'].keyframe_insert('default_value',frame=fr); pl.energy=pw; pl.keyframe_insert('energy',frame=fr)
for a in ((0,1.9,3600),(TPULL,1.9,3600),(TPULL+30,2.2,7000),(150,5,16000),(190,10,60000),(TREL,30,300000),(TREL+14,250,3e6),(TREL+28,2500,3e7),(END,9000,1.5e8)): glow(*a)
cd=bpy.data.cameras.new('c'); cam=bpy.data.objects.new('c',cd); col.objects.link(cam); sc.camera=cam; cd.sensor_fit='VERTICAL'; cd.sensor_height=36; cd.lens=44; cd.dof.use_dof=True; cd.dof.aperture_fstop=float(os.environ.get('FST','.05')); cd.clip_end=5000
foc=bpy.data.objects.new('f',None); col.objects.link(foc); foc.location=(0,-.6,1.4); cd.dof.focus_object=foc
for fr in range(0,END+1,6):
    u=fr/END; q=u*u*(3-2*u); az=math.radians(-104+20*q); dist=31-3.5*q+9*max(0,u-.45); hgt=10.5-1.5*q; o=Vector((dist*math.cos(az),dist*math.sin(az),hgt)); cam.location=o; tg=Vector((.6*(1-q),1.0*(1-q),4.6-.6*q)); cam.rotation_euler=(tg-o).to_track_quat('-Z','Y').to_euler(); cam.keyframe_insert('location',frame=fr); cam.keyframe_insert('rotation_euler',frame=fr)
# ---------- render settings
r=sc.render; r.engine='CYCLES'; r.resolution_x,r.resolution_y=1080,1920; r.resolution_percentage=PCT; cy=sc.cycles; cy.device='CPU'; cy.samples=SPP; cy.use_denoising=True; cy.denoiser='OPENIMAGEDENOISE'; cy.use_adaptive_sampling=True; cy.adaptive_threshold=.03; cy.max_bounces=8; cy.transmission_bounces=8; cy.caustics_reflective=False; cy.caustics_refractive=False; cy.sample_clamp_indirect=4; r.use_persistent_data=True
r.use_motion_blur=True; r.motion_blur_shutter=.5; sc.view_settings.view_transform='AgX'; sc.view_settings.look='AgX - Medium High Contrast'; sc.view_settings.exposure=float(os.environ.get('EXP','.35')); r.image_settings.file_format='PNG'
if __name__=='__main__':
    os.makedirs(OUT,exist_ok=True)
    for f in range(0,min(F1,END+1)):
        sc.frame_set(f)
        if f>=F0 and (f-F0)%STEP==0 and SPP>0:
            r.filepath=f'{OUT}/k_{f:04d}.png'
            if not os.path.exists(r.filepath): bpy.ops.render.render(write_still=True)
        if SPP==0 and f%30==0: print(f,[(o.name,tuple(round(x,1) for x in o.matrix_world.translation)) for o,_,_ in dyn[:8]],flush=True)
