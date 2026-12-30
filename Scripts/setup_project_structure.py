"""
Run inside Unreal Engine 5 Editor (PythonScriptPlugin enabled):
  py "<ProjectDir>/Scripts/setup_project_structure.py"

Creates:
- /Game/Veyra folder taxonomy matching Docs/06_Technical_Implementation_Plan.md
- /Game/Veyra/Materials/MPC_WorldState with WindIntensity, RainIntensity, SurfaceWetness, MemoryCorruption
- /Game/Veyra/Materials/PhysicalMaterials/PM_* matching Config/DefaultEngine.ini SurfaceTypes
"""

import unreal

FOLDERS = [
    "/Game/Veyra/Maps",
    "/Game/Veyra/Materials/Masters",
    "/Game/Veyra/Materials/Functions",
    "/Game/Veyra/Materials/Instances",
    "/Game/Veyra/Materials/Decals",
    "/Game/Veyra/Materials/PhysicalMaterials",
    "/Game/Veyra/Environments/Forest",
    "/Game/Veyra/Environments/House17_Ext",
    "/Game/Veyra/Environments/House17_Int",
    "/Game/Veyra/Environments/Facility",
    "/Game/Veyra/Environments/FinalRoom",
    "/Game/Veyra/Props/Hero",
    "/Game/Veyra/Props/Furniture",
    "/Game/Veyra/Props/Clutter",
    "/Game/Veyra/Props/Story",
    "/Game/Veyra/Props/Interactive",
    "/Game/Veyra/PCG/Graphs",
    "/Game/Veyra/VFX/Niagara",
    "/Game/Veyra/Audio/MetaSounds",
    "/Game/Veyra/Audio/Ambience",
    "/Game/Veyra/Audio/Foley",
    "/Game/Veyra/Audio/TapeRecordings",
    "/Game/Veyra/Audio/Reverb",
    "/Game/Veyra/Blueprints",
    "/Game/Veyra/Input",
    "/Game/Veyra/Data/MemoryStates",
    "/Game/Veyra/_Staging",
]

MPC_PARAMS = [
    ("WindIntensity", 0.55),
    ("RainIntensity", 0.45),
    ("SurfaceWetness", 0.80),
    ("MemoryCorruption", 0.00),
]

PHYSICAL_SURFACES = [
    ("PM_Mud", unreal.PhysicalSurface.SURFACE_TYPE1, 0.90),
    ("PM_Gravel", unreal.PhysicalSurface.SURFACE_TYPE2, 0.85),
    ("PM_WetWood", unreal.PhysicalSurface.SURFACE_TYPE3, 0.50),
    ("PM_DryWood", unreal.PhysicalSurface.SURFACE_TYPE4, 0.75),
    ("PM_Tile", unreal.PhysicalSurface.SURFACE_TYPE5, 0.60),
    ("PM_Concrete", unreal.PhysicalSurface.SURFACE_TYPE6, 0.80),
    ("PM_MetalGrate", unreal.PhysicalSurface.SURFACE_TYPE7, 0.55),
    ("PM_Puddle", unreal.PhysicalSurface.SURFACE_TYPE8, 0.30),
]


def ensure_folders():
    for folder in FOLDERS:
        if not unreal.EditorAssetLibrary.does_directory_exist(folder):
            unreal.EditorAssetLibrary.make_directory(folder)
            unreal.log(f"[THRR] Created folder: {folder}")


def ensure_mpc_world_state():
    path = "/Game/Veyra/Materials/MPC_WorldState"
    if unreal.EditorAssetLibrary.does_asset_exist(path):
        mpc = unreal.EditorAssetLibrary.load_asset(path)
    else:
        factory = unreal.MaterialParameterCollectionFactoryNew()
        mpc = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
            "MPC_WorldState",
            "/Game/Veyra/Materials",
            unreal.MaterialParameterCollection,
            factory,
        )
        unreal.log("[THRR] Created MPC_WorldState")

    existing = {p.get_editor_property("parameter_name") for p in mpc.get_editor_property("scalar_parameters")}
    scalar_list = list(mpc.get_editor_property("scalar_parameters"))
    for name, default_val in MPC_PARAMS:
        if unreal.Name(name) not in existing:
            param = unreal.CollectionScalarParameter()
            param.set_editor_property("parameter_name", unreal.Name(name))
            param.set_editor_property("default_value", default_val)
            scalar_list.append(param)
            unreal.log(f"[THRR] Added MPC scalar: {name} = {default_val}")

    mpc.set_editor_property("scalar_parameters", scalar_list)
    unreal.EditorAssetLibrary.save_loaded_asset(mpc)


def ensure_physical_materials():
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    folder = "/Game/Veyra/Materials/PhysicalMaterials"
    for name, surface_enum, friction in PHYSICAL_SURFACES:
        asset_path = f"{folder}/{name}"
        if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
            pm = unreal.EditorAssetLibrary.load_asset(asset_path)
        else:
            factory = unreal.PhysicalMaterialFactoryNew()
            pm = tools.create_asset(name, folder, unreal.PhysicalMaterial, factory)
            unreal.log(f"[THRR] Created PhysicalMaterial: {name}")

        pm.set_editor_property("surface_type", surface_enum)
        pm.set_editor_property("friction", friction)
        unreal.EditorAssetLibrary.save_loaded_asset(pm)


def main():
    ensure_folders()
    ensure_mpc_world_state()
    ensure_physical_materials()
    unreal.log("[THRR] Project structure setup complete.")


if __name__ == "__main__":
    main()
