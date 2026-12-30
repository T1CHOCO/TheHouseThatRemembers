"""
Run inside Unreal Engine 5 Editor for Phase 13 / asset QA checks:
  py "<ProjectDir>/Scripts/audit_assets.py"

Scans /Game/Veyra and writes a JSON report to Saved/AssetAuditReport.json
flagging static meshes without collision/Nanite and unverified staging assets.
"""

import json
import os
import unreal


def main():
    registry = unreal.AssetRegistryHelpers.get_asset_registry()
    assets = registry.get_assets_by_path("/Game/Veyra", recursive=True)

    report = {
        "total_assets": len(assets),
        "static_meshes_missing_collision": [],
        "static_meshes_nanite_disabled": [],
        "staging_assets": [],
    }

    for asset_data in assets:
        package_name = str(asset_data.package_name)
        if "/_Staging/" in package_name:
            report["staging_assets"].append(package_name)

        if str(asset_data.asset_class_path.asset_name) == "StaticMesh":
            mesh = asset_data.get_asset()
            if not mesh:
                continue

            body_setup = mesh.get_editor_property("body_setup")
            if body_setup is None:
                report["static_meshes_missing_collision"].append(package_name)
            else:
                agg = body_setup.get_editor_property("agg_geom")
                has_simple = bool(
                    agg.get_editor_property("box_elems")
                    or agg.get_editor_property("sphere_elems")
                    or agg.get_editor_property("sphyl_elems")
                    or agg.get_editor_property("convex_elems")
                )
                if not has_simple:
                    report["static_meshes_missing_collision"].append(package_name)

            nanite = mesh.get_editor_property("nanite_settings")
            if nanite and not nanite.get_editor_property("enabled"):
                report["static_meshes_nanite_disabled"].append(package_name)

    out_dir = os.path.join(unreal.Paths.project_saved_dir(), "THRR")
    os.makedirs(out_dir, exist_ok=True)
    out_path = os.path.join(out_dir, "AssetAuditReport.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(report, handle, indent=2)

    unreal.log(
        f"[THRR] Audit complete: {report['total_assets']} assets scanned, "
        f"{len(report['static_meshes_missing_collision'])} meshes missing simple collision, "
        f"{len(report['staging_assets'])} staging assets. Saved to {out_path}"
    )


if __name__ == "__main__":
    main()
