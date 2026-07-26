import argparse
import bpy
import sys

def parse_args():
    values = sys.argv[sys.argv.index('--') + 1:] if '--' in sys.argv else []
    parser = argparse.ArgumentParser(description='Asset pipeline GLB cleanup')
    parser.add_argument('--input', required=True)
    parser.add_argument('--output', required=True)
    parser.add_argument('--tri-target', type=int, required=True)
    return parser.parse_args(values)

args = parse_args()
bpy.ops.object.select_all(action='SELECT')
bpy.ops.object.delete(use_global=False)
bpy.ops.import_scene.gltf(filepath=args.input)
meshes = [obj for obj in bpy.context.scene.objects if obj.type == 'MESH']
if not meshes:
    raise RuntimeError('No mesh was imported from input GLB.')
for obj in meshes:
    bpy.context.view_layer.objects.active = obj
    obj.select_set(True)
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)
    triangles = sum(len(poly.vertices) - 2 for poly in obj.data.polygons)
    if triangles > args.tri_target:
        modifier = obj.modifiers.new(name='AssetPipelineDecimate', type='DECIMATE')
        modifier.ratio = max(0.01, args.tri_target / triangles)
        bpy.ops.object.modifier_apply(modifier=modifier.name)
    obj.select_set(False)
bpy.ops.object.select_all(action='SELECT')
bpy.context.view_layer.objects.active = meshes[0]
bpy.ops.object.origin_set(type='ORIGIN_GEOMETRY', center='BOUNDS')
bpy.ops.export_scene.fbx(filepath=args.output, use_selection=True, add_leaf_bones=False, apply_scale_options='FBX_SCALE_ALL')
