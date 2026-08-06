"""Convert a static Tripo GLB into a normalized Blender file and Unreal FBX."""

from __future__ import annotations

import argparse
import hashlib
import json
import sys
from pathlib import Path

import bpy
from mathutils import Vector


def parse_args() -> argparse.Namespace:
    argv = sys.argv[sys.argv.index("--") + 1 :] if "--" in sys.argv else []
    parser = argparse.ArgumentParser()
    parser.add_argument("--input", required=True, type=Path)
    parser.add_argument("--asset-name", required=True)
    parser.add_argument("--target-height", required=True, type=float)
    parser.add_argument("--blend-out", required=True, type=Path)
    parser.add_argument("--fbx-out", required=True, type=Path)
    parser.add_argument("--report-out", required=True, type=Path)
    return parser.parse_args(argv)


def clear_scene() -> None:
    bpy.ops.object.select_all(action="SELECT")
    bpy.ops.object.delete(use_global=False)


def world_bounds(objects: list[bpy.types.Object]) -> tuple[Vector, Vector]:
    corners = [obj.matrix_world @ Vector(corner) for obj in objects for corner in obj.bound_box]
    if not corners:
        raise RuntimeError("No object bounds were available")
    return (
        Vector((min(v.x for v in corners), min(v.y for v in corners), min(v.z for v in corners))),
        Vector((max(v.x for v in corners), max(v.y for v in corners), max(v.z for v in corners))),
    )


def select_only(obj: bpy.types.Object) -> None:
    bpy.ops.object.select_all(action="DESELECT")
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj


def normalize_static_mesh(asset_name: str, target_height: float) -> bpy.types.Object:
    meshes = [obj for obj in bpy.context.scene.objects if obj.type == "MESH"]
    armatures = [obj for obj in bpy.context.scene.objects if obj.type == "ARMATURE"]
    if armatures:
        raise RuntimeError(
            "Armature detected. Static conversion stopped; use the skeletal pipeline instead."
        )
    if not meshes:
        raise RuntimeError("The GLB contains no mesh objects")

    bpy.ops.object.select_all(action="DESELECT")
    for obj in meshes:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = meshes[0]
    if len(meshes) > 1:
        bpy.ops.object.join()
    mesh = bpy.context.view_layer.objects.active

    for obj in list(bpy.context.scene.objects):
        if obj != mesh:
            bpy.data.objects.remove(obj, do_unlink=True)

    mesh.name = asset_name
    mesh.data.name = asset_name
    select_only(mesh)
    bpy.ops.object.transform_apply(location=False, rotation=True, scale=True)

    minimum, maximum = world_bounds([mesh])
    source_height = maximum.z - minimum.z
    if source_height <= 0:
        raise RuntimeError("The mesh has a zero or negative height")
    scale_factor = target_height / source_height
    mesh.scale = (scale_factor, scale_factor, scale_factor)
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)

    minimum, maximum = world_bounds([mesh])
    mesh.location += Vector(
        (-(minimum.x + maximum.x) / 2, -(minimum.y + maximum.y) / 2, -minimum.z)
    )
    bpy.ops.object.transform_apply(location=True, rotation=False, scale=False)

    base_name = asset_name[3:] if asset_name.startswith("SM_") else asset_name
    used_materials = [material for material in mesh.data.materials if material]
    for index, material in enumerate(used_materials, start=1):
        suffix = "" if len(used_materials) == 1 else f"_{index:02d}"
        material.name = f"M_{base_name}{suffix}"
    images: list[bpy.types.Image] = []
    for material in used_materials:
        if not material.use_nodes or not material.node_tree:
            continue
        for node in material.node_tree.nodes:
            if node.type == "TEX_IMAGE" and node.image and node.image not in images:
                images.append(node.image)
    for index, image in enumerate(images, start=1):
        suffix = "BaseColor" if index == 1 else f"Image_{index:02d}"
        image.name = f"T_{base_name}_{suffix}"

    mesh.data.validate(clean_customdata=False)
    return mesh


def dimensions(objects: list[bpy.types.Object]) -> tuple[float, float, float]:
    minimum, maximum = world_bounds(objects)
    value = maximum - minimum
    return tuple(round(component, 6) for component in value)


def main() -> None:
    args = parse_args()
    if not args.input.is_file():
        raise FileNotFoundError(args.input)
    if args.target_height <= 0:
        raise ValueError("Target height must be greater than zero")

    for output in (args.blend_out, args.fbx_out, args.report_out):
        output.parent.mkdir(parents=True, exist_ok=True)

    clear_scene()
    result = bpy.ops.import_scene.gltf(filepath=str(args.input))
    if "FINISHED" not in result:
        raise RuntimeError(f"GLB import failed: {result}")

    mesh = normalize_static_mesh(args.asset_name, args.target_height)
    processed_dimensions = dimensions([mesh])
    vertex_count = len(mesh.data.vertices)
    triangle_count = sum(len(poly.loop_indices) - 2 for poly in mesh.data.polygons)
    material_count = len([material for material in mesh.data.materials if material])

    bpy.ops.wm.save_as_mainfile(filepath=str(args.blend_out), compress=True)
    select_only(mesh)
    export_result = bpy.ops.export_scene.fbx(
        filepath=str(args.fbx_out),
        check_existing=False,
        use_selection=True,
        object_types={"MESH"},
        global_scale=1.0,
        apply_unit_scale=True,
        apply_scale_options="FBX_SCALE_UNITS",
        axis_forward="-Y",
        axis_up="Z",
        use_space_transform=True,
        bake_space_transform=True,
        use_mesh_modifiers=True,
        mesh_smooth_type="FACE",
        use_mesh_edges=False,
        use_tspace=True,
        use_triangles=False,
        use_custom_props=False,
        bake_anim=False,
        path_mode="COPY",
        embed_textures=True,
        use_metadata=True,
    )
    if "FINISHED" not in export_result:
        raise RuntimeError(f"FBX export failed: {export_result}")

    clear_scene()
    import_result = bpy.ops.import_scene.fbx(filepath=str(args.fbx_out))
    if "FINISHED" not in import_result:
        raise RuntimeError(f"FBX verification import failed: {import_result}")
    verified_meshes = [obj for obj in bpy.context.scene.objects if obj.type == "MESH"]
    verified_dimensions = dimensions(verified_meshes)
    height_error = abs(verified_dimensions[2] - args.target_height)
    if height_error > 0.02:
        raise RuntimeError(
            f"FBX height verification failed: expected {args.target_height}, "
            f"got {verified_dimensions[2]}"
        )

    report = {
        "status": "ok",
        "asset_name": args.asset_name,
        "source": str(args.input.resolve()),
        "source_sha256": hashlib.sha256(args.input.read_bytes()).hexdigest(),
        "target_height_m": args.target_height,
        "processed_dimensions_m": processed_dimensions,
        "vertices": vertex_count,
        "triangles": triangle_count,
        "materials": material_count,
        "blend_output": str(args.blend_out.resolve()),
        "fbx_output": str(args.fbx_out.resolve()),
        "fbx_size_bytes": args.fbx_out.stat().st_size,
        "fbx_verified_dimensions_m": verified_dimensions,
        "fbx_height_error_m": round(height_error, 6),
    }
    args.report_out.write_text(json.dumps(report, indent=2), encoding="utf-8")
    print("TAMER_ASSET_CONVERSION_OK")
    print(json.dumps(report, ensure_ascii=False))


if __name__ == "__main__":
    main()
