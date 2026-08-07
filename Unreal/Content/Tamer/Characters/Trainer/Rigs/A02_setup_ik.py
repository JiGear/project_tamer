import unreal


RIG_FOLDER = "/Game/Tamer/Characters/Trainer/Rigs"
SOURCE_RIG_PATH = f"{RIG_FOLDER}/IKR_Mannequin"
TARGET_RIG_PATH = f"{RIG_FOLDER}/IKR_Trainer160"
RETARGETER_PATH = f"{RIG_FOLDER}/RTG_Mannequin_To_Trainer160"
TARGET_MESH_PATH = "/Game/Tamer/Characters/Trainer/SK_Trainer160_Visual"

TARGET_CHAINS = (
    ("Root", "Hip", "Hip"),
    ("Spine", "Waist", "Spine02"),
    ("Neck", "NeckTwist01", "Head"),
    ("LeftArm", "L_Clavicle", "L_Hand"),
    ("RightArm", "R_Clavicle", "R_Hand"),
    ("LeftLeg", "L_Thigh", "L_ToeBase"),
    ("RightLeg", "R_Thigh", "R_ToeBase"),
)


def require_asset(path):
    asset = unreal.load_asset(path)
    if asset is None:
        raise RuntimeError(f"Required asset is missing: {path}")
    return asset


def load_or_create_ik_rig(asset_tools):
    existing = unreal.load_asset(TARGET_RIG_PATH)
    if existing is not None:
        return existing

    created = asset_tools.create_asset(
        asset_name="IKR_Trainer160",
        package_path=RIG_FOLDER,
        asset_class=unreal.IKRigDefinition,
        factory=unreal.IKRigDefinitionFactory(),
    )
    if created is None:
        raise RuntimeError(f"Failed to create {TARGET_RIG_PATH}")
    return created


def configure_target_ik_rig(target_rig, target_mesh):
    controller = unreal.IKRigController.get_controller(target_rig)
    if controller is None:
        raise RuntimeError("Failed to acquire IKRigController")

    if not controller.set_skeletal_mesh(target_mesh):
        raise RuntimeError("Failed to assign SK_Trainer160_Visual")

    if not controller.set_retarget_root("Hip"):
        raise RuntimeError("Failed to set Hip as Retarget Root")

    for chain_name, start_bone, end_bone in TARGET_CHAINS:
        controller.remove_retarget_chain(chain_name)
        created_name = str(
            controller.add_retarget_chain(
                chain_name,
                start_bone,
                end_bone,
                "",
            )
        )
        if created_name != chain_name:
            raise RuntimeError(
                f"Chain creation failed: requested={chain_name}, created={created_name}"
            )

    for chain_name, expected_start, expected_end in TARGET_CHAINS:
        actual_start = str(controller.get_retarget_chain_start_bone(chain_name))
        actual_end = str(controller.get_retarget_chain_end_bone(chain_name))
        if actual_start != expected_start or actual_end != expected_end:
            raise RuntimeError(
                f"Chain verification failed for {chain_name}: "
                f"{actual_start}->{actual_end}, expected "
                f"{expected_start}->{expected_end}"
            )

    actual_root = str(controller.get_retarget_root())
    if actual_root != "Hip":
        raise RuntimeError(f"Retarget Root verification failed: {actual_root}")


def load_or_create_retargeter(asset_tools, source_rig, target_rig):
    retargeter = unreal.load_asset(RETARGETER_PATH)
    if retargeter is None:
        retargeter = asset_tools.create_asset(
            asset_name="RTG_Mannequin_To_Trainer160",
            package_path=RIG_FOLDER,
            asset_class=unreal.IKRetargeter,
            factory=unreal.IKRetargetFactory(),
        )
    if retargeter is None:
        raise RuntimeError(f"Failed to create {RETARGETER_PATH}")

    controller = unreal.IKRetargeterController.get_controller(retargeter)
    if controller is None:
        raise RuntimeError("Failed to acquire IKRetargeterController")

    controller.set_ik_rig(unreal.RetargetSourceOrTarget.SOURCE, source_rig)
    controller.set_ik_rig(unreal.RetargetSourceOrTarget.TARGET, target_rig)
    controller.remove_all_ops()
    controller.add_default_ops()
    return retargeter


def main():
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    source_rig = require_asset(SOURCE_RIG_PATH)
    source_controller = unreal.IKRigController.get_controller(source_rig)
    if source_controller is None or not source_controller.set_retarget_root("pelvis"):
        raise RuntimeError("Failed to set source retarget root to pelvis")
    if str(source_controller.get_retarget_root()) != "pelvis":
        raise RuntimeError("Source retarget root verification failed")
    target_mesh = require_asset(TARGET_MESH_PATH)

    target_rig = load_or_create_ik_rig(asset_tools)
    configure_target_ik_rig(target_rig, target_mesh)
    retargeter = load_or_create_retargeter(asset_tools, source_rig, target_rig)

    if not unreal.EditorAssetLibrary.save_asset(TARGET_RIG_PATH, False):
        raise RuntimeError(f"Failed to save {TARGET_RIG_PATH}")
    if not unreal.EditorAssetLibrary.save_asset(SOURCE_RIG_PATH, False):
        raise RuntimeError(f"Failed to save {SOURCE_RIG_PATH}")
    if not unreal.EditorAssetLibrary.save_asset(RETARGETER_PATH, False):
        raise RuntimeError(f"Failed to save {RETARGETER_PATH}")

    unreal.log("A02_IK_SETUP_OK")
    unreal.log(f"Target Rig: {TARGET_RIG_PATH}")
    unreal.log(f"Retargeter: {RETARGETER_PATH}")
    for chain_name, start_bone, end_bone in TARGET_CHAINS:
        unreal.log(f"Chain {chain_name}: {start_bone} -> {end_bone}")


if __name__ == "__main__":
    main()
