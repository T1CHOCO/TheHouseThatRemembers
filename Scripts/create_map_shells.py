"""
Run inside Unreal Engine 5 Editor AFTER setup_project_structure.py:
  py "<ProjectDir>/Scripts/create_map_shells.py"

Creates the clean map shells matching Docs/03_Level_Layout.md and places
only baseline atmospheric lighting actors inside WP_VeyraMain (no placeholder
cube blockout geometry).
"""

import unreal

LEVEL_SHELLS = [
    "/Game/Veyra/Maps/WP_VeyraMain",
    "/Game/Veyra/Maps/LI_H17_GF",
    "/Game/Veyra/Maps/LI_H17_UF",
    "/Game/Veyra/Maps/LI_Basement",
    "/Game/Veyra/Maps/LI_Facility",
    "/Game/Veyra/Maps/LI_FinalMemory",
]


def setup_main_lighting():
    level_sys = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    actor_sys = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)

    level_sys.load_level("/Game/Veyra/Maps/WP_VeyraMain")

    existing_labels = {a.get_actor_label() for a in actor_sys.get_all_level_actors()}

    if "THRR_MoonKeyLight" not in existing_labels:
        moon = actor_sys.spawn_actor_from_class(
            unreal.DirectionalLight,
            unreal.Vector(0, 0, 4000),
            unreal.Rotator(-32.0, 145.0, 0.0),
        )
        moon.set_actor_label("THRR_MoonKeyLight")
        lc = moon.light_component
        lc.set_editor_property("mobility", unreal.ComponentMobility.MOVABLE)
        lc.set_editor_property("intensity", 1.2)
        lc.set_editor_property("use_temperature", True)
        lc.set_editor_property("temperature", 7600.0)
        lc.set_editor_property("atmosphere_sun_light", True)
        lc.set_editor_property("cast_volumetric_shadow", True)

    if "THRR_SkyAtmosphere" not in existing_labels:
        sky = actor_sys.spawn_actor_from_class(unreal.SkyAtmosphere, unreal.Vector(0, 0, 0))
        sky.set_actor_label("THRR_SkyAtmosphere")

    if "THRR_SkyLight" not in existing_labels:
        skylight = actor_sys.spawn_actor_from_class(unreal.SkyLight, unreal.Vector(0, 0, 4200))
        skylight.set_actor_label("THRR_SkyLight")
        slc = skylight.light_component
        slc.set_editor_property("mobility", unreal.ComponentMobility.MOVABLE)
        slc.set_editor_property("real_time_capture", True)
        slc.set_editor_property("intensity", 0.6)

    if "THRR_HeightFog" not in existing_labels:
        fog = actor_sys.spawn_actor_from_class(unreal.ExponentialHeightFog, unreal.Vector(0, 0, 800))
        fog.set_actor_label("THRR_HeightFog")
        fc = fog.component
        fc.set_editor_property("fog_density", 0.018)
        fc.set_editor_property("enable_volumetric_fog", True)
        fc.set_editor_property("volumetric_fog_distance", 12000.0)

    if "THRR_GlobalPostProcess" not in existing_labels:
        ppv = actor_sys.spawn_actor_from_class(unreal.PostProcessVolume, unreal.Vector(0, 0, 0))
        ppv.set_actor_label("THRR_GlobalPostProcess")
        ppv.set_editor_property("unbound", True)
        settings = ppv.get_editor_property("settings")
        settings.set_editor_property("override_auto_exposure_min_brightness", True)
        settings.set_editor_property("auto_exposure_min_brightness", -2.0)
        settings.set_editor_property("override_auto_exposure_max_brightness", True)
        settings.set_editor_property("auto_exposure_max_brightness", 4.0)
        settings.set_editor_property("override_bloom_intensity", True)
        settings.set_editor_property("bloom_intensity", 0.32)
        settings.set_editor_property("override_vignette_intensity", True)
        settings.set_editor_property("vignette_intensity", 0.22)
        ppv.set_editor_property("settings", settings)

    level_sys.save_current_level()
    unreal.log("[THRR] Baseline atmospheric rig saved to WP_VeyraMain.")


def main():
    level_sys = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    for map_path in LEVEL_SHELLS:
        if not unreal.EditorAssetLibrary.does_asset_exist(map_path):
            level_sys.new_level(map_path)
            level_sys.save_current_level()
            unreal.log(f"[THRR] Created level shell: {map_path}")
        else:
            unreal.log(f"[THRR] Skipping existing level: {map_path}")

    setup_main_lighting()


if __name__ == "__main__":
    main()
