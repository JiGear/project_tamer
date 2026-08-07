import unreal


TARGET_FOLDER = "/Game/Tamer/Characters/Trainer/Animations"
RETARGETER_PATH = (
    "/Game/Tamer/Characters/Trainer/Rigs/RTG_Mannequin_To_Trainer160"
)
SOURCE_RIG_PATH = "/Game/Tamer/Characters/Trainer/Rigs/IKR_Mannequin"
TARGET_RIG_PATH = "/Game/Tamer/Characters/Trainer/Rigs/IKR_Trainer160"
SOURCE_MESH_PATH = "/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple"
TARGET_MESH_PATH = "/Game/Tamer/Characters/Trainer/SK_Trainer160_Visual"
EXPECTED_OPS = (
    "Pelvis Motion",
    "FK Chains",
    "Run IK Rig",
    "Root Motion",
    "Remap Curves",
)

ANIMATIONS = (
    (
        "/Game/Characters/Mannequins/Anims/Unarmed/MM_Idle",
        "AS_Trainer160_Idle",
    ),
    (
        "/Game/Characters/Mannequins/Anims/Unarmed/Jog/MF_Unarmed_Jog_Fwd",
        "AS_Trainer160_Move",
    ),
    (
        "/Game/Characters/Mannequins/Anims/Unarmed/Jump/MM_Jump",
        "AS_Trainer160_Jump",
    ),
    (
        "/Game/Characters/Mannequins/Anims/Unarmed/Attack/MM_Attack_01",
        "AS_Trainer160_Command",
    ),
    (
        "/Game/Characters/Mannequins/Anims/Unarmed/Attack/MM_Attack_02",
        "AS_Trainer160_Skill1",
    ),
    (
        "/Game/Characters/Mannequins/Anims/Unarmed/Attack/MM_ChargedAttack",
        "AS_Trainer160_Skill2",
    ),
    (
        "/Game/Characters/Mannequins/Anims/Rifle/HitReact/"
        "MM_HitReact_Front_Lgt_01",
        "AS_Trainer160_Hit",
    ),
    (
        "/Game/Characters/Mannequins/Anims/Death/MM_Death_Front_01",
        "AS_Trainer160_Death",
    ),
)


def require_asset(path):
    asset = unreal.load_asset(path)
    if asset is None:
        raise RuntimeError(f"Required asset is missing: {path}")
    return asset


def retarget_one(
    asset_subsystem, retargeter, source_mesh, target_mesh, source_path, target_name
):
    source_data = asset_subsystem.find_asset_data(source_path)
    if not source_data.is_valid():
        raise RuntimeError(f"Source Animation Sequence is missing: {source_path}")

    target_path = f"{TARGET_FOLDER}/{target_name}"
    source_name = source_path.rsplit("/", 1)[-1]
    created = unreal.IKRetargetBatchOperation.duplicate_and_retarget(
        assets_to_retarget=[source_data],
        source_mesh=source_mesh,
        target_mesh=target_mesh,
        ik_retarget_asset=retargeter,
        search=source_name,
        replace=target_name,
        prefix="",
        suffix="",
        target_path=TARGET_FOLDER,
        use_source_path=False,
        include_referenced_assets=False,
        overwrite_existing_files=True,
    )
    if not created:
        raise RuntimeError(f"Retarget produced no asset for {source_path}")

    target_asset = unreal.load_asset(target_path)
    if target_asset is None:
        raise RuntimeError(f"Expected target was not created: {target_path}")

    # CharacterMovement remains the only movement authority for this prototype.
    for property_name, value in (
        ("enable_root_motion", False),
        ("force_root_lock", True),
    ):
        try:
            target_asset.set_editor_property(property_name, value)
        except Exception as exc:
            unreal.log_warning(
                f"A02 property not available on {target_name}: "
                f"{property_name} ({exc})"
            )

    if not unreal.EditorAssetLibrary.save_asset(target_path, False):
        raise RuntimeError(f"Failed to save {target_path}")
    return target_path


def main():
    retargeter = require_asset(RETARGETER_PATH)
    source_rig = require_asset(SOURCE_RIG_PATH)
    target_rig = require_asset(TARGET_RIG_PATH)
    source_mesh = require_asset(SOURCE_MESH_PATH)
    target_mesh = require_asset(TARGET_MESH_PATH)
    source_controller = unreal.IKRigController.get_controller(source_rig)
    if source_controller is None or not source_controller.set_retarget_root("pelvis"):
        raise RuntimeError("Failed to set source retarget root to pelvis")
    if str(source_controller.get_retarget_root()) != "pelvis":
        raise RuntimeError("Source retarget root verification failed")
    retarget_controller = unreal.IKRetargeterController.get_controller(retargeter)
    if retarget_controller is None:
        raise RuntimeError("Failed to acquire IK retargeter controller")
    retarget_controller.set_ik_rig(
        unreal.RetargetSourceOrTarget.SOURCE, source_rig
    )
    retarget_controller.set_ik_rig(
        unreal.RetargetSourceOrTarget.TARGET, target_rig
    )
    retarget_controller.remove_all_ops()
    retarget_controller.add_default_ops()
    retarget_controller.assign_ik_rig_to_all_ops(
        unreal.RetargetSourceOrTarget.SOURCE, source_rig
    )
    retarget_controller.assign_ik_rig_to_all_ops(
        unreal.RetargetSourceOrTarget.TARGET, target_rig
    )
    actual_ops = tuple(
        str(retarget_controller.get_op_name(index))
        for index in range(retarget_controller.get_num_retarget_ops())
    )
    if actual_ops != EXPECTED_OPS:
        raise RuntimeError(
            f"Unexpected retarget op stack: {actual_ops}; expected {EXPECTED_OPS}"
        )
    if not unreal.EditorAssetLibrary.save_asset(SOURCE_RIG_PATH, False):
        raise RuntimeError("Failed to save source IK rig")
    if not unreal.EditorAssetLibrary.save_asset(RETARGETER_PATH, False):
        raise RuntimeError("Failed to save retargeter")
    asset_subsystem = unreal.get_editor_subsystem(unreal.EditorAssetSubsystem)
    unreal.EditorAssetLibrary.make_directory(TARGET_FOLDER)

    created_paths = []
    for source_path, target_name in ANIMATIONS:
        created_paths.append(
            retarget_one(
                asset_subsystem,
                retargeter,
                source_mesh,
                target_mesh,
                source_path,
                target_name,
            )
        )

    missing = [
        path
        for path in created_paths
        if not unreal.EditorAssetLibrary.does_asset_exist(path)
    ]
    if missing:
        raise RuntimeError(f"Retarget verification failed, missing: {missing}")

    unreal.log("A02_RETARGET_ANIMS_OK")
    for path in created_paths:
        unreal.log(f"Retargeted Animation: {path}")


if __name__ == "__main__":
    main()
