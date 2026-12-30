"""
Run inside Unreal Engine 5 Editor AFTER setup_project_structure.py:
  py "<ProjectDir>/Scripts/create_master_materials.py"

Creates the 11 parent Master Material graphs documented in
Docs/04_Material_Production_Plan.md with calibrated PBR scalar/texture
parameters ready for scanned Megascans/custom ORM textures.
"""

import unreal

MASTER_SPECS = [
    ("M_Master_Wood", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
    ("M_Master_Concrete", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
    ("M_Master_Brick", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
    ("M_Master_RustedMetal", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
    ("M_Master_Glass", unreal.BlendMode.BLEND_TRANSLUCENT, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
    ("M_Master_WetSurface", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
    ("M_Master_Mud", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
    ("M_Master_Stone", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
    ("M_Master_Foliage", unreal.BlendMode.BLEND_MASKED, unreal.MaterialShadingModel.MSM_TWO_SIDED_FOLIAGE, True),
    ("M_Master_Fabric", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, True),
    ("M_Master_PaintedWall", unreal.BlendMode.BLEND_OPAQUE, unreal.MaterialShadingModel.MSM_DEFAULT_LIT, False),
]


def build_master_material(name, blend_mode, shading_model, two_sided):
    folder = "/Game/Veyra/Materials/Masters"
    full_path = f"{folder}/{name}"
    if unreal.EditorAssetLibrary.does_asset_exist(full_path):
        unreal.log(f"[THRR] Skipping existing material: {full_path}")
        return

    mat = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
        name,
        folder,
        unreal.Material,
        unreal.MaterialFactoryNew(),
    )
    mat.set_editor_property("blend_mode", blend_mode)
    mat.set_editor_property("shading_model", shading_model)
    mat.set_editor_property("two_sided", two_sided)

    mel = unreal.MaterialEditingLibrary

    default_bc = unreal.load_asset("/Engine/EngineResources/DefaultTexture")
    default_white = unreal.load_asset("/Engine/EngineResources/WhiteSquareTexture")
    default_normal = unreal.load_asset("/Engine/EngineMaterials/DefaultNormal")

    bc_param = mel.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -550, -250)
    bc_param.set_editor_property("parameter_name", unreal.Name("BaseColor"))
    if default_bc:
        bc_param.set_editor_property("texture", default_bc)

    tint_param = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -550, -40)
    tint_param.set_editor_property("parameter_name", unreal.Name("AlbedoTint"))
    tint_param.set_editor_property("default_value", unreal.LinearColor(1.0, 1.0, 1.0, 1.0))

    bc_mul = mel.create_material_expression(mat, unreal.MaterialExpressionMultiply, -260, -160)
    mel.connect_material_expressions(bc_param, "RGB", bc_mul, "A")
    mel.connect_material_expressions(tint_param, "", bc_mul, "B")
    mel.connect_material_property(bc_mul, "", unreal.MaterialProperty.MP_BASE_COLOR)

    # Packed ORM (R=AO, G=Roughness, B=Metallic)
    orm_param = mel.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -550, 220)
    orm_param.set_editor_property("parameter_name", unreal.Name("ORM"))
    # Only assign default texture when its sRGB flag matches Linear Color sampler;
    # otherwise UE5 fails material compilation with a sampler-type mismatch.
    if default_white and not default_white.get_editor_property("srgb"):
        orm_param.set_editor_property("texture", default_white)
        orm_param.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_LINEAR_COLOR)
    else:
        if default_white:
            orm_param.set_editor_property("texture", default_white)
        orm_param.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
        unreal.log_warning(
            f"[THRR] {name}: ORM parameter uses temporary Color sampler for sRGB default texture. "
            "Switch sampler_type to Linear Color when assigning a real packed ORM texture."
        )

    rough_mul_param = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -550, 480)
    rough_mul_param.set_editor_property("parameter_name", unreal.Name("RoughnessMultiplier"))
    rough_mul_param.set_editor_property("default_value", 1.0)

    rough_mul = mel.create_material_expression(mat, unreal.MaterialExpressionMultiply, -260, 320)
    mel.connect_material_expressions(orm_param, "G", rough_mul, "A")
    mel.connect_material_expressions(rough_mul_param, "", rough_mul, "B")

    mel.connect_material_property(orm_param, "R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION)
    mel.connect_material_property(rough_mul, "", unreal.MaterialProperty.MP_ROUGHNESS)
    mel.connect_material_property(orm_param, "B", unreal.MaterialProperty.MP_METALLIC)

    nrm_param = mel.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -550, 640)
    nrm_param.set_editor_property("parameter_name", unreal.Name("Normal"))
    if default_normal:
        nrm_param.set_editor_property("texture", default_normal)
    nrm_param.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_NORMAL)
    mel.connect_material_property(nrm_param, "RGB", unreal.MaterialProperty.MP_NORMAL)

    if shading_model == unreal.MaterialShadingModel.MSM_TWO_SIDED_FOLIAGE:
        sss_param = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -260, 620)
        sss_param.set_editor_property("parameter_name", unreal.Name("SubsurfaceColor"))
        sss_param.set_editor_property("default_value", unreal.LinearColor(0.18, 0.28, 0.12, 1.0))
        mel.connect_material_property(sss_param, "", unreal.MaterialProperty.MP_SUBSURFACE_COLOR)

    if blend_mode == unreal.BlendMode.BLEND_MASKED:
        mel.connect_material_property(bc_param, "A", unreal.MaterialProperty.MP_OPACITY_MASK)

    if blend_mode == unreal.BlendMode.BLEND_TRANSLUCENT:
        opacity_param = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -260, 520)
        opacity_param.set_editor_property("parameter_name", unreal.Name("Opacity"))
        opacity_param.set_editor_property("default_value", 0.28)
        mel.connect_material_property(opacity_param, "", unreal.MaterialProperty.MP_OPACITY)

    mel.recompile_material(mat)
    unreal.EditorAssetLibrary.save_loaded_asset(mat)
    unreal.log(f"[THRR] Created master material: {full_path}")


def main():
    for spec in MASTER_SPECS:
        build_master_material(*spec)
    unreal.log("[THRR] Master material creation pass complete.")


if __name__ == "__main__":
    main()
