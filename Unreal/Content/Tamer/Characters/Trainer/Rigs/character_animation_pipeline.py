"""Config-driven IK retarget and Animation Blueprint preparation pipeline.

Run from Unreal Editor with Tools > Execute Python Script.  The adjacent JSON
manifest is the only character-specific input.  The script is intentionally
idempotent: existing retargeted animations are preserved unless the manifest
explicitly opts into replacement.
"""

import json
import os

import unreal


MANIFEST_FILE = "trainer160_animation_pipeline.json"


def require_asset(path):
    asset = unreal.load_asset(path)
    if asset is None:
        raise RuntimeError(f"Required asset is missing: {path}")
    return asset


def load_manifest():
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), MANIFEST_FILE)
    with open(path, "r", encoding="utf-8") as stream:
        data = json.load(stream)
    required = (
        "character_id",
        "target_mesh",
        "target_skeleton",
        "rig_folder",
        "animation_folder",
        "source_rig",
        "target_rig_name",
        "retargeter_name",
        "anim_blueprint_name",
        "retarget_root",
        "chains",
        "animations",
    )
    missing = [key for key in required if key not in data]
    if missing:
        raise RuntimeError(f"Manifest fields are missing: {missing}")
    return data


def configure_target_rig(config, asset_tools, target_mesh):
    path = f"{config['rig_folder']}/{config['target_rig_name']}"
    rig = unreal.load_asset(path)
    if rig is None:
        rig = asset_tools.create_asset(
            config["target_rig_name"],
            config["rig_folder"],
            unreal.IKRigDefinition,
            unreal.IKRigDefinitionFactory(),
        )
    if rig is None:
        raise RuntimeError(f"Failed to create target IK Rig: {path}")

    controller = unreal.IKRigController.get_controller(rig)
    if controller is None or not controller.set_skeletal_mesh(target_mesh):
        raise RuntimeError(f"Failed to assign target mesh to {path}")
    if not controller.set_retarget_root(config["retarget_root"]):
        raise RuntimeError(f"Failed to set retarget root on {path}")

    for chain_name, start_bone, end_bone in config["chains"]:
        controller.remove_retarget_chain(chain_name)
        created = str(
            controller.add_retarget_chain(chain_name, start_bone, end_bone, "")
        )
        if created != chain_name:
            raise RuntimeError(f"Failed to create chain {chain_name}: {created}")

    if not unreal.EditorAssetLibrary.save_asset(path, False):
        raise RuntimeError(f"Failed to save target IK Rig: {path}")
    return rig, path


def configure_retargeter(config, asset_tools, source_rig, target_rig):
    path = f"{config['rig_folder']}/{config['retargeter_name']}"
    retargeter = unreal.load_asset(path)
    if retargeter is None:
        retargeter = asset_tools.create_asset(
            config["retargeter_name"],
            config["rig_folder"],
            unreal.IKRetargeter,
            unreal.IKRetargetFactory(),
        )
    if retargeter is None:
        raise RuntimeError(f"Failed to create IK Retargeter: {path}")

    controller = unreal.IKRetargeterController.get_controller(retargeter)
    if controller is None:
        raise RuntimeError(f"Failed to acquire retargeter controller: {path}")
    controller.set_ik_rig(unreal.RetargetSourceOrTarget.SOURCE, source_rig)
    controller.set_ik_rig(unreal.RetargetSourceOrTarget.TARGET, target_rig)
    controller.remove_all_ops()
    controller.add_default_ops()
    if not unreal.EditorAssetLibrary.save_asset(path, False):
        raise RuntimeError(f"Failed to save IK Retargeter: {path}")
    return retargeter, path


def retarget_missing_animations(config, retargeter):
    subsystem = unreal.get_editor_subsystem(unreal.EditorAssetSubsystem)
    target_folder = config["animation_folder"]
    replace = bool(config.get("replace_existing_animations", False))
    unreal.EditorAssetLibrary.make_directory(target_folder)
    outputs = []

    for source_path, target_name in config["animations"]:
        target_path = f"{target_folder}/{target_name}"
        if unreal.EditorAssetLibrary.does_asset_exist(target_path) and not replace:
            outputs.append(target_path)
            continue

        source_data = subsystem.find_asset_data(source_path)
        if not source_data.is_valid():
            raise RuntimeError(f"Source animation is missing: {source_path}")
        source_name = source_path.rsplit("/", 1)[-1]
        created = unreal.IKRetargetBatchOperation.duplicate_and_retarget(
            assets_to_retarget=[source_data],
            source_mesh=None,
            target_mesh=None,
            ik_retarget_asset=retargeter,
            search=source_name,
            replace=target_name,
            prefix="",
            suffix="",
            target_path=target_folder,
            use_source_path=False,
            include_referenced_assets=False,
            overwrite_existing_files=replace,
        )
        if not created:
            raise RuntimeError(f"Retarget produced no asset: {source_path}")

        animation = require_asset(target_path)
        for property_name, value in (
            ("enable_root_motion", False),
            ("force_root_lock", True),
        ):
            try:
                animation.set_editor_property(property_name, value)
            except Exception as exc:
                unreal.log_warning(
                    f"Optional animation property unavailable: "
                    f"{target_name}.{property_name} ({exc})"
                )
        if not unreal.EditorAssetLibrary.save_asset(target_path, False):
            raise RuntimeError(f"Failed to save animation: {target_path}")
        outputs.append(target_path)
    return outputs


def configure_animation_blueprint(config, asset_tools, target_skeleton, target_mesh):
    folder = config["animation_folder"]
    name = config["anim_blueprint_name"]
    path = f"{folder}/{name}"
    blueprint = unreal.load_asset(path)
    if blueprint is None:
        factory = unreal.AnimBlueprintFactory()
        factory.set_editor_property("target_skeleton", target_skeleton)
        factory.set_editor_property("parent_class", unreal.AnimInstance)
        blueprint = asset_tools.create_asset(name, folder, unreal.AnimBlueprint, factory)
    if blueprint is None:
        raise RuntimeError(f"Failed to create Animation Blueprint: {path}")

    blueprint.set_editor_property("target_skeleton", target_skeleton)
    try:
        blueprint.set_preview_mesh(target_mesh, False)
    except Exception as exc:
        unreal.log_warning(f"Preview mesh assignment skipped: {exc}")
    if not unreal.EditorAssetLibrary.save_asset(path, False):
        raise RuntimeError(f"Failed to save Animation Blueprint: {path}")
    return path


def log_anim_graph_capabilities(blueprint):
    """Log only the node menu entries needed to finish the reusable template."""
    try:
        graph_editor = unreal.BlueprintGraphEditor.get_graph_editor_by_name(
            blueprint, "AnimGraph"
        )
        if graph_editor is None:
            unreal.log_warning("AnimGraph capability scan skipped: graph not found")
            return
        wanted = (
            "sequence player",
            "시퀀스 플레이어",
            "blend poses by bool",
            "bool",
            "defaultslot",
            "reference pose",
            "ref pose",
            "레퍼런스 포즈",
        )
        matches = [
            name
            for name in graph_editor.list_available_nodes([])
            if any(token in name.lower() for token in wanted)
        ]
        unreal.log("ANIM_GRAPH_NODE_SCAN_BEGIN")
        for name in matches[:120]:
            unreal.log(f"ANIM_GRAPH_NODE: {name}")
        unreal.log("ANIM_GRAPH_NODE_SCAN_END")
    except Exception as exc:
        unreal.log_warning(f"AnimGraph capability scan failed: {exc}")


def main():
    config = load_manifest()
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    target_mesh = require_asset(config["target_mesh"])
    target_skeleton = require_asset(config["target_skeleton"])
    source_rig = require_asset(config["source_rig"])

    target_rig, target_rig_path = configure_target_rig(
        config, asset_tools, target_mesh
    )
    retargeter, retargeter_path = configure_retargeter(
        config, asset_tools, source_rig, target_rig
    )
    animations = retarget_missing_animations(config, retargeter)
    anim_blueprint_path = configure_animation_blueprint(
        config, asset_tools, target_skeleton, target_mesh
    )
    anim_blueprint = require_asset(anim_blueprint_path)
    log_anim_graph_capabilities(anim_blueprint)

    expected = [target_rig_path, retargeter_path, anim_blueprint_path] + animations
    missing = [
        path for path in expected if not unreal.EditorAssetLibrary.does_asset_exist(path)
    ]
    if missing:
        raise RuntimeError(f"Pipeline verification failed, missing: {missing}")

    unreal.log("CHARACTER_ANIMATION_PIPELINE_OK")
    unreal.log(f"Character: {config['character_id']}")
    unreal.log(f"Animation Blueprint prepared: {anim_blueprint_path}")
    unreal.log("Next automation stage: author AnimGraph and connect owner Blueprint")


if __name__ == "__main__":
    main()
