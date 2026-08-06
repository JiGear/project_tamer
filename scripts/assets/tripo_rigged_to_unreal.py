"""Rig-preserving Tripo GLB conversion for the Trainer preview asset."""

from __future__ import annotations

import argparse
import hashlib
import json
import sys
from pathlib import Path

import bpy
from mathutils import Vector

EXPECTED_ACTIONS = {"NlaTrack": (1.0, 260.0), "NlaTrack.001": (1.0, 20.0)}
_conversion_args: argparse.Namespace | None = None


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
    for datablocks in (bpy.data.actions, bpy.data.armatures, bpy.data.meshes, bpy.data.materials):
        for datablock in list(datablocks):
            if datablock.users == 0:
                datablocks.remove(datablock)


def body_meshes() -> list[bpy.types.Object]:
    return [
        obj for obj in bpy.context.scene.objects
        if obj.type == "MESH" and obj.parent and obj.parent.type == "ARMATURE"
    ]


def armature() -> bpy.types.Object:
    objects = [obj for obj in bpy.context.scene.objects if obj.type == "ARMATURE"]
    if len(objects) != 1:
        raise RuntimeError(f"Expected exactly one armature, found {len(objects)}")
    return objects[0]


def world_bounds(objects: list[bpy.types.Object]) -> tuple[Vector, Vector]:
    depsgraph = bpy.context.evaluated_depsgraph_get()
    corners = []
    for obj in objects:
        evaluated = obj.evaluated_get(depsgraph)
        corners.extend(evaluated.matrix_world @ Vector(corner) for corner in evaluated.bound_box)
    if not corners:
        raise RuntimeError("No mesh bounds were available")
    return (
        Vector((min(v.x for v in corners), min(v.y for v in corners), min(v.z for v in corners))),
        Vector((max(v.x for v in corners), max(v.y for v in corners), max(v.z for v in corners))),
    )


def height(objects: list[bpy.types.Object]) -> float:
    minimum, maximum = world_bounds(objects)
    return maximum.z - minimum.z


def mesh_stats(meshes: list[bpy.types.Object]) -> dict:
    return {
        "mesh_count": len(meshes),
        "vertices": sum(len(obj.data.vertices) for obj in meshes),
        "triangles": sum(sum(len(poly.vertices) - 2 for poly in obj.data.polygons) for obj in meshes),
        "materials": sum(len([slot for slot in obj.data.materials if slot]) for obj in meshes),
        "mesh_materials": {obj.name: [slot.name if slot else None for slot in obj.data.materials] for obj in meshes},
        "weight_signature": {
            obj.name: [
                [
                    (obj.vertex_groups[group.group].name, round(group.weight, 6))
                    for group in sorted(vertex.groups, key=lambda entry: entry.group)
                ]
                for vertex in obj.data.vertices
            ]
            for obj in meshes
        },
    }


def report_mesh_stats(stats: dict) -> dict:
    """Keep the machine report compact while validation compares every weight."""
    weight_bytes = json.dumps(stats["weight_signature"], sort_keys=True).encode("utf-8")
    return {
        key: value for key, value in stats.items() if key != "weight_signature"
    } | {"weight_sha256": hashlib.sha256(weight_bytes).hexdigest()}


def material_texture_mapping() -> dict[str, dict[str, str]]:
    mapping: dict[str, dict[str, str]] = {}
    for material in sorted((m for m in bpy.data.materials if m and m.use_nodes), key=lambda m: m.name):
        roles: dict[str, str] = {}
        for node in material.node_tree.nodes:
            if node.type != "TEX_IMAGE" or not node.image:
                continue
            label = node.label.upper()
            role = "basecolor" if "BASE COLOR" in label else "normal" if "NORMAL" in label else "rm" if "ROUGHNESS" in label else None
            if role:
                roles[role] = node.image.name
        if roles:
            mapping[material.name] = roles
    return mapping


def skeleton_map(rig: bpy.types.Object) -> dict[str, str | None]:
    return {bone.name: bone.parent.name if bone.parent else None for bone in rig.data.bones}


def action_stats() -> dict[str, list[float]]:
    # Blender's FBX importer prefixes take names with "Armature|Armature|".
    # Compare the source take name, not that importer-owned transport prefix.
    return {
        action.name.rsplit("|", 1)[-1]: [float(action.frame_range[0]), float(action.frame_range[1])]
        for action in bpy.data.actions
    }


def validate_source() -> dict:
    rig = armature()
    meshes = body_meshes()
    if len(rig.data.bones) != 41:
        raise RuntimeError(f"Expected 41 bones, found {len(rig.data.bones)}")
    if len(meshes) != 62:
        raise RuntimeError(f"Expected 62 skinned mesh parts, found {len(meshes)}")
    for obj in meshes:
        modifier = next((mod for mod in obj.modifiers if mod.type == "ARMATURE" and mod.object == rig), None)
        if not modifier or not obj.vertex_groups:
            raise RuntimeError(f"Skinned mesh validation failed: {obj.name}")
    actions = action_stats()
    if actions != {name: list(bounds) for name, bounds in EXPECTED_ACTIONS.items()}:
        raise RuntimeError(f"Unexpected action set/ranges: {actions}")
    texture_mapping = material_texture_mapping()
    if len(texture_mapping) != 62 or any(set(roles) != {"basecolor", "normal", "rm"} for roles in texture_mapping.values()):
        raise RuntimeError("Source material image/node mapping is not 62 x basecolor/normal/rm")
    return {"rig": rig, "meshes": meshes, "height_m": height(meshes), "mesh_stats": mesh_stats(meshes), "skeleton": skeleton_map(rig), "actions": actions, "texture_mapping": texture_mapping}


def remove_only_icosphere() -> list[str]:
    candidates = [obj for obj in bpy.context.scene.objects if obj.type == "MESH" and obj.name == "Icosphere"]
    if len(candidates) != 1:
        raise RuntimeError(f"Expected exactly one Icosphere candidate, found {len(candidates)}")
    candidate = candidates[0]
    if candidate.parent or candidate.vertex_groups or any(mod.type == "ARMATURE" for mod in candidate.modifiers):
        raise RuntimeError("Icosphere is not the expected unparented, unskinned object")
    bpy.data.objects.remove(candidate, do_unlink=True)
    return ["Icosphere"]


def scale_complete_root_hierarchy(rig: bpy.types.Object, target_height: float) -> float:
    source_height = height(body_meshes())
    if source_height <= 0:
        raise RuntimeError("Source body has zero height")
    factor = target_height / source_height
    roots = [obj for obj in bpy.context.scene.objects if obj.parent is None and (obj == rig or rig in obj.children_recursive)]
    # The imported hierarchy has ParentNode as its sole root; do not scale both root and descendants.
    if len(roots) != 1:
        raise RuntimeError(f"Expected one complete rig hierarchy root, found {[obj.name for obj in roots]}")
    roots[0].scale = tuple(component * factor for component in roots[0].scale)
    bpy.context.view_layer.update()
    if abs(height(body_meshes()) - target_height) > 0.02:
        raise RuntimeError("Root scale did not produce requested body height")
    return factor


def select_export_set(rig: bpy.types.Object, meshes: list[bpy.types.Object]) -> None:
    bpy.ops.object.select_all(action="DESELECT")
    rig.select_set(True)
    for obj in meshes:
        obj.select_set(True)
    bpy.context.view_layer.objects.active = rig


def export_fbx(path: Path, rig: bpy.types.Object, meshes: list[bpy.types.Object], all_actions: bool) -> None:
    select_export_set(rig, meshes)
    result = bpy.ops.export_scene.fbx(
        filepath=str(path), check_existing=False, use_selection=True,
        object_types={"ARMATURE", "MESH"}, add_leaf_bones=False,
        use_armature_deform_only=False, bake_anim=True,
        bake_anim_use_all_actions=all_actions, bake_anim_use_nla_strips=False,
        bake_anim_step=1.0, bake_anim_simplify_factor=0.0,
        # Unreal's FBX factory consumes centimeters; retain Blender's meter-space
        # source and apply the FBX transport conversion only at export.
        global_scale=100.0, path_mode="COPY", embed_textures=True, axis_forward="-Y", axis_up="Z",
        apply_unit_scale=True, apply_scale_options="FBX_SCALE_UNITS",
        use_mesh_modifiers=True, mesh_smooth_type="FACE", use_tspace=True,
    )
    if "FINISHED" not in result:
        raise RuntimeError(f"FBX export failed for {path.name}: {result}")


def export_action_fbx(path: Path, rig: bpy.types.Object, action: bpy.types.Action) -> None:
    if not rig.animation_data:
        rig.animation_data_create()
    rig.animation_data.action = action
    bpy.ops.object.select_all(action="DESELECT")
    rig.select_set(True)
    bpy.context.view_layer.objects.active = rig
    result = bpy.ops.export_scene.fbx(
        filepath=str(path), check_existing=False, use_selection=True,
        object_types={"ARMATURE"}, add_leaf_bones=False,
        use_armature_deform_only=False, bake_anim=True,
        bake_anim_use_all_actions=False, bake_anim_use_nla_strips=False,
        bake_anim_step=1.0, bake_anim_simplify_factor=0.0,
        global_scale=100.0, axis_forward="-Y", axis_up="Z", apply_unit_scale=True,
        apply_scale_options="FBX_SCALE_UNITS",
    )
    if "FINISHED" not in result:
        raise RuntimeError(f"Action FBX export failed for {path.name}: {result}")


def export_source_textures(asset_name: str, fbx_path: Path) -> dict[str, dict[str, str]]:
    """Extract the GLB's packed PBR images with their material-role mapping.

    Unreal's FBX importer does not reliably materialize embedded textures, so the
    authoritative GLB images are exported as PNG and imported independently.
    """
    texture_dir = fbx_path.parents[2] / "Textures" / asset_name
    texture_dir.mkdir(parents=True, exist_ok=True)
    mapping: dict[str, dict[str, str]] = {}
    for material in sorted((m for m in bpy.data.materials if m and m.use_nodes), key=lambda m: m.name):
        roles: dict[str, str] = {}
        for node in material.node_tree.nodes:
            if node.type != "TEX_IMAGE" or not node.image:
                continue
            label = node.label.upper()
            role = "basecolor" if "BASE COLOR" in label else "normal" if "NORMAL" in label else "rm" if "ROUGHNESS" in label else None
            if not role:
                raise RuntimeError(f"Unknown image role on {material.name}: {node.label}")
            image = node.image
            output = texture_dir / f"{material.name}_{role}.png"
            image.filepath_raw = str(output)
            image.file_format = "PNG"
            image.save()
            if not output.is_file():
                raise RuntimeError(f"Failed to extract {image.name} to {output}")
            roles[role] = str(output.resolve())
        if set(roles) != {"basecolor", "normal", "rm"}:
            raise RuntimeError(f"Expected basecolor/normal/rm textures for {material.name}, got {roles}")
        mapping[material.name] = roles
    if len(mapping) != 62:
        raise RuntimeError(f"Expected 62 textured materials, got {len(mapping)}")
    return mapping


def verify_fbx(fbx_path: Path, expected: dict) -> dict:
    clear_scene()
    # Inverse the Unreal-targeted centimeter transport scale for the required
    # Blender-meter round-trip validation.
    result = bpy.ops.import_scene.fbx(filepath=str(fbx_path), global_scale=0.01)
    if "FINISHED" not in result:
        raise RuntimeError(f"FBX verification import failed: {result}")
    rig = armature()
    meshes = body_meshes()
    observed = {
        "armatures": 1,
        "bones": len(rig.data.bones),
        "height_m": height(meshes),
        "mesh_stats": mesh_stats(meshes),
        "skeleton": skeleton_map(rig),
        "actions": action_stats(),
        "texture_mapping": material_texture_mapping(),
        "icosphere_present": any(obj.name == "Icosphere" for obj in bpy.context.scene.objects),
    }
    if observed["bones"] != 41 or observed["mesh_stats"]["mesh_count"] != 62:
        raise RuntimeError(f"FBX rig/mesh count failed: {observed['bones']} bones, {observed['mesh_stats']['mesh_count']} meshes")
    if observed["skeleton"] != expected["skeleton"]:
        raise RuntimeError("FBX bone parent graph changed")
    if observed["mesh_stats"]["vertices"] != expected["mesh_stats"]["vertices"] or observed["mesh_stats"]["triangles"] != expected["mesh_stats"]["triangles"]:
        raise RuntimeError("FBX vertex or triangle totals changed")
    if observed["mesh_stats"]["mesh_materials"] != expected["mesh_stats"]["mesh_materials"]:
        raise RuntimeError("FBX material assignments changed")
    if observed["mesh_stats"]["weight_signature"] != expected["mesh_stats"]["weight_signature"]:
        raise RuntimeError("FBX skin weights changed")
    # FBX preserves material assignments but the Blender FBX importer does not
    # reconstruct glTF node graphs. Record that observed mapping (normally empty)
    # and validate appearance through the separately extracted source image map.
    observed["texture_mapping_preserved_by_fbx"] = observed["texture_mapping"] == expected["texture_mapping"]
    if observed["icosphere_present"] or abs(observed["height_m"] - expected["target_height_m"]) > 0.02:
        raise RuntimeError("FBX Icosphere or height validation failed")
    actions = observed["actions"]
    if set(actions) != set(EXPECTED_ACTIONS) or any(abs(actions[name][0] - rng[0]) > 0.01 or abs(actions[name][1] - rng[1]) > 0.01 for name, rng in EXPECTED_ACTIONS.items()):
        raise RuntimeError(f"FBX action validation failed: {actions}")
    return observed


def convert_rigged(asset_name: str, target_height: float) -> dict:
    """Convert using the CLI-bound paths and return the complete validation report."""
    if _conversion_args is None:
        raise RuntimeError("convert_rigged requires CLI configuration; call main()")
    args = _conversion_args
    if not args.input.is_file() or target_height <= 0:
        raise ValueError("Input must exist and target height must be positive")
    clear_scene()
    if "FINISHED" not in bpy.ops.import_scene.gltf(filepath=str(args.input)):
        raise RuntimeError("GLB import failed")
    source = validate_source()
    removed = remove_only_icosphere()
    factor = scale_complete_root_hierarchy(source["rig"], target_height)
    processed = validate_source()
    source_texture_mapping = export_source_textures(asset_name, args.fbx_out)
    bpy.ops.wm.save_as_mainfile(filepath=str(args.blend_out), compress=True)
    export_fbx(args.fbx_out, source["rig"], body_meshes(), all_actions=True)
    action_paths = {}
    for action_name in EXPECTED_ACTIONS:
        suffix = action_name.replace(".", "_")
        path = args.fbx_out.with_name(f"{args.fbx_out.stem}_{suffix}{args.fbx_out.suffix}")
        export_action_fbx(path, source["rig"], bpy.data.actions[action_name])
        action_paths[action_name] = str(path.resolve())
    round_trip = verify_fbx(args.fbx_out, {**processed, "target_height_m": target_height})
    return {
        "status": "ok", "asset_name": asset_name,
        "source": str(args.input.resolve()),
        "source_sha256": hashlib.sha256(args.input.read_bytes()).hexdigest(),
        "target_height_m": target_height, "scale_factor": factor,
        "removed_objects": removed,
        "source_validation": {"height_m": source["height_m"], "stats": report_mesh_stats(source["mesh_stats"]), "skeleton": source["skeleton"], "actions": source["actions"], "texture_mapping": source["texture_mapping"]},
        "processed": {"height_m": processed["height_m"], "stats": report_mesh_stats(processed["mesh_stats"]), "actions": processed["actions"], "texture_mapping": processed["texture_mapping"]},
        "source_texture_mapping": source_texture_mapping,
        "fbx_output": str(args.fbx_out.resolve()), "animation_fbx_outputs": action_paths,
        "round_trip": {**round_trip, "mesh_stats": report_mesh_stats(round_trip["mesh_stats"])},
    }


def main() -> None:
    global _conversion_args
    args = parse_args()
    _conversion_args = args
    for path in (args.blend_out, args.fbx_out, args.report_out):
        path.parent.mkdir(parents=True, exist_ok=True)
    report = convert_rigged(args.asset_name, args.target_height)
    args.report_out.write_text(json.dumps(report, indent=2), encoding="utf-8")
    print("status: ok")
    print(json.dumps({"status": "ok", "report": str(args.report_out)}))


if __name__ == "__main__":
    main()
