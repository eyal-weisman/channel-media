import bpy,time,math
print(bpy.app.version_string)
bpy.ops.wm.read_factory_settings(use_empty=True); sc=bpy.context.scene
M='/home/claude/channel-media/scenes/space/'
bpy.ops.mesh.primitive_uv_sphere_add(segments=128,ring_count=64,radius=1); o=bpy.context.object; bpy.ops.object.shade_smooth()
m=bpy.data.materials.new('moon'); m.use_nodes=True; n=m.node_tree.nodes; l=m.node_tree.links; b=n['Principled BSDF']; b.inputs['Roughness'].default_value=1
i=n.new('ShaderNodeTexImage'); i.image=bpy.data.images.load(M+'moon.jpg'); l.new(i.outputs[0],b.inputs['Base Color'])
j=n.new('ShaderNodeTexImage'); j.image=bpy.data.images.load(M+'moon_bump.jpg'); j.image.colorspace_settings.name='Non-Color'; u=n.new('ShaderNodeBump'); u.inputs['Strength'].default_value=.6; u.inputs['Distance'].default_value=.03; l.new(j.outputs[0],u.inputs['Height']); l.new(u.outputs[0],b.inputs['Normal']); o.data.materials.append(m)
import random; random.seed(1)
t=bpy.data.textures.new('r','VORONOI'); t.noise_scale=.7; t2=bpy.data.textures.new('r2','CLOUDS'); t2.noise_scale=.15
r=bpy.data.materials.new('rock'); r.use_nodes=True; rb=r.node_tree.nodes['Principled BSDF']; rb.inputs['Base Color'].default_value=(.16,.15,.14,1); rb.inputs['Roughness'].default_value=1
for k in range(60):
    bpy.ops.mesh.primitive_ico_sphere_add(subdivisions=4,radius=random.uniform(.03,.22),location=(random.uniform(-1.6,1.6),random.uniform(-2.5,-.6),random.uniform(-2.4,2.4)),rotation=[random.uniform(0,6) for _ in range(3)]); q=bpy.context.object; q.scale=[random.uniform(.6,1.3) for _ in range(3)]
    for tx,s in ((t,.12),(t2,.03)): d=q.modifiers.new('d','DISPLACE'); d.texture=tx; d.strength=s; d.texture_coords='GLOBAL'
    q.data.materials.append(r)
bpy.ops.object.light_add(type='SUN',rotation=(math.radians(60),0,math.radians(-55))); bpy.context.object.data.energy=5; bpy.context.object.data.angle=.009
bpy.ops.object.camera_add(location=(0,-7,0),rotation=(math.pi/2,0,0)); sc.camera=bpy.context.object; sc.camera.data.dof.use_dof=True; sc.camera.data.dof.focus_distance=6; sc.camera.data.dof.aperture_fstop=.25
w=bpy.data.worlds.new('w'); sc.world=w; w.use_nodes=True; w.node_tree.nodes['Background'].inputs[0].default_value=(0,0,0,1)
sc.render.engine='CYCLES'; sc.cycles.samples=32; sc.cycles.use_denoising=True; sc.render.resolution_x=1080; sc.render.resolution_y=1920; sc.view_settings.look='AgX - Medium High Contrast'
sc.render.filepath='/tmp/bl.png'; a=time.time(); bpy.ops.render.render(write_still=True); print('RENDER s',time.time()-a)
