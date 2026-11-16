"""Headless Blender import and icon rendering. Never touches the user's open scene."""
import bpy,json,sys,math
import numpy as np
from pathlib import Path
from mathutils import Vector
root=Path(sys.argv[sys.argv.index('--')+1]);limit=int(sys.argv[-1]) if sys.argv[-1].isdigit() else 9999
selected=set(json.loads(Path(sys.argv[sys.argv.index('--folders')+1]).read_text()))if '--folders'in sys.argv else None
results=json.loads((root/'evidence/blender_render_checks.json').read_text())if selected is not None else[]
for meta in sorted((root/'submissions').rglob('submission.json'))[:limit]:
    dst=meta.parent
    if selected is not None and dst.relative_to(root/'submissions').as_posix()not in selected:continue
    results=[r for r in results if r['package']!=str(meta.relative_to(root))]
    try:
        bpy.ops.wm.read_factory_settings(use_empty=True)
        bpy.ops.import_scene.gltf(filepath=str(dst/'preview.glb'))
        scene=bpy.context.scene
        scene.render.engine='CYCLES';scene.cycles.samples=8
        scene.render.film_transparent=True
        scene.render.image_settings.file_format='PNG';scene.render.image_settings.color_mode='RGBA'
        scene.view_settings.view_transform='Standard'
        dg=bpy.context.evaluated_depsgraph_get();coords=[]
        meshes=[o for o in scene.objects if o.type=='MESH']
        for ob in meshes:
            ev=ob.evaluated_get(dg);mesh=ev.to_mesh()
            mesh.calc_loop_triangles()
            used=set(v for tri in mesh.loop_triangles if tri.area>1e-12 for v in tri.vertices)
            coords.extend(ev.matrix_world@mesh.vertices[v].co for v in used)
            ev.to_mesh_clear()
        low=Vector([min(v[k] for v in coords) for k in range(3)]);high=Vector([max(v[k] for v in coords) for k in range(3)])
        center=(low+high)/2;size=max(high-low)
        camdata=bpy.data.cameras.new('Submission Camera');cam=bpy.data.objects.new('Submission Camera',camdata);scene.collection.objects.link(cam)
        cam.location=center+Vector((.40,-1.65,.25))*size;cam.rotation_euler=(center-cam.location).to_track_quat('-Z','Y').to_euler()
        camdata.type='ORTHO';camdata.ortho_scale=size*1.25;camdata.clip_end=max(1000,size*20);scene.camera=cam
        world=bpy.data.worlds.new('Submission World');world.use_nodes=True;world.node_tree.nodes.get('Background').inputs[0].default_value=(.7,.7,.7,1);world.node_tree.nodes.get('Background').inputs[1].default_value=.8;scene.world=world
        for offset,power in [((2,3,4),500),((-3,1,2),300)]:
            ld=bpy.data.lights.new('Softbox','AREA');ld.energy=power*size*size;ld.shape='DISK';ld.size=size*3
            lo=bpy.data.objects.new('Softbox',ld);scene.collection.objects.link(lo);lo.location=center+Vector(offset)*size;lo.rotation_euler=(center-lo.location).to_track_quat('-Z','Y').to_euler()
        scene.render.resolution_x=750;scene.render.resolution_y=650;scene.render.resolution_percentage=100;scene.render.filepath=str(dst/'preview.png');bpy.ops.render.render(write_still=True)
        temp=bpy.data.images.load(str(dst/'preview.png'),check_existing=False)
        pixels=np.array(temp.pixels[:]).reshape(650,750,4);ys,xs=np.where(pixels[:,:,3]>.05)
        if len(xs):
            dx=((xs.min()+xs.max())/2/750-.5)*camdata.ortho_scale*750/650
            dy=((ys.min()+ys.max())/2/650-.5)*camdata.ortho_scale
            cam.location+=cam.rotation_euler.to_matrix()@Vector((dx,dy,0))
            camdata.ortho_scale*=max((ys.max()-ys.min()+1)/650,(xs.max()-xs.min()+1)/750)*1.12
        bpy.data.images.remove(temp)
        for filename,w,h in [('preview.png',750,650),('icon.png',148,125)]:
            scene.render.resolution_x=w;scene.render.resolution_y=h;scene.render.resolution_percentage=100;scene.render.filepath=str(dst/filename);bpy.ops.render.render(write_still=True)
        results.append({'package':str(meta.relative_to(root)),'import':'passed','meshes':len(meshes),'vertices':sum(len(o.data.vertices) for o in meshes),'triangles':sum(len(o.data.polygons) for o in meshes),'icons':'rendered'})
    except Exception as ex:results.append({'package':str(meta.relative_to(root)),'error':repr(ex)})
    (root/'evidence/blender_render_checks.json').write_text(json.dumps(results,indent=2))
    print('PACKAGE_RESULT',json.dumps(results[-1]),flush=True)
