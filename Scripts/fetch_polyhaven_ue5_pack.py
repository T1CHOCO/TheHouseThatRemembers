#!/usr/bin/env python3
"""
Downloads CC0 Poly Haven HDRIs, 2K scanned PBR sets (converted to UE 5.5
DirectX -Y Normal + packed linear ORM), and scanned 3D models directly to
/mnt/STORAGE.0/TheHouseThatRemembers/UE5_AssetPack/.

Resumable: existing non-empty files are skipped.
"""

import concurrent.futures
import json
import sys
import urllib.request
from pathlib import Path

import numpy as np
from PIL import Image

PACK = Path("/mnt/STORAGE.0/TheHouseThatRemembers/UE5_AssetPack")
HEADERS = {"User-Agent": "THRR-UE5-Pack/1.0"}

HDRIS = ["kloppenheim_02", "aarfontein_night"]

TEX_MAP = {
    "brown_mud_leaves_01": ("M_Master_Mud", "/Game/Veyra/Materials/Instances"),
    "brick_moss_001": ("M_Master_Brick", "/Game/Veyra/Materials/Instances"),
    "roof_slates_02": ("M_Master_Stone", "/Game/Veyra/Materials/Instances"),
    "distressed_painted_planks": ("M_Master_Wood", "/Game/Veyra/Materials/Instances"),
    "blue_plaster_weathered": ("M_Master_PaintedWall", "/Game/Veyra/Materials/Instances"),
    "chipped_concrete": ("M_Master_Concrete", "/Game/Veyra/Materials/Instances"),
    "green_metal_rust": ("M_Master_RustedMetal", "/Game/Veyra/Materials/Instances"),
}

CORE_MODELS = {
    "Lantern_01": ("/Game/Veyra/Props/Hero", True),
    "wooden_lantern_01": ("/Game/Veyra/Props/Hero", True),
    "ArmChair_01": ("/Game/Veyra/Props/Furniture", True),
    "ClassicConsole_01": ("/Game/Veyra/Props/Furniture", True),
    "vintage_grandfather_clock_01": ("/Game/Veyra/Props/Furniture", True),
    "chemistry_set": ("/Game/Veyra/Props/Hero", True),
    "vintage_radio_transceiver": ("/Game/Veyra/Props/Hero", True),
    "desk_lamp_arm_01": ("/Game/Veyra/Props/Interactive", True),
    "industrial_caged_sconce": ("/Game/Veyra/Environments/Facility", True),
    "Barrel_01": ("/Game/Veyra/Environments/Facility", True),
    "boulder_01": ("/Game/Veyra/Environments/Forest", True),
    "dead_tree_trunk": ("/Game/Veyra/Environments/Forest", True),
    "fern_02": ("/Game/Veyra/Environments/Forest", False),
}

TREE_MODELS = {
    "fir_tree_01": ("/Game/Veyra/Environments/Forest", False, "1k"),
    "fir_sapling_medium": ("/Game/Veyra/Environments/Forest", False, "1k"),
}


def fetch_json(url: str) -> dict:
    req = urllib.request.Request(url, headers=HEADERS)
    with urllib.request.urlopen(req, timeout=30) as r:
        return json.loads(r.read().decode())


def download_file(url: str, dst: Path) -> None:
    if dst.exists() and dst.stat().st_size > 1000:
        return
    dst.parent.mkdir(parents=True, exist_ok=True)
    tmp = dst.with_suffix(dst.suffix + ".part")
    req = urllib.request.Request(url, headers=HEADERS)
    with urllib.request.urlopen(req, timeout=180) as r, open(tmp, "wb") as out:
        while True:
            chunk = r.read(1024 * 256)
            if not chunk:
                break
            out.write(chunk)
    tmp.replace(dst)


def dl_hdri(asset_id: str) -> str:
    files = fetch_json(f"https://api.polyhaven.com/files/{asset_id}")
    dst = PACK / "HDRIs" / f"{asset_id}_2k.hdr"
    download_file(files["hdri"]["2k"]["hdr"]["url"], dst)
    return f"HDRI OK: {dst.name} ({dst.stat().st_size // 1024} KB)"


def dl_and_convert_texture(asset_id: str) -> dict:
    master, ue_dest = TEX_MAP[asset_id]
    files = fetch_json(f"https://api.polyhaven.com/files/{asset_id}")
    raw = PACK / "_raw_tex" / asset_id
    dst = PACK / "Textures" / "PBR" / asset_id
    dst.mkdir(parents=True, exist_ok=True)

    got = {}
    for key in ("Diffuse", "nor_gl", "Rough", "Displacement"):
        if key in files and "2k" in files[key]:
            fmt = "jpg" if "jpg" in files[key]["2k"] else ("png" if "png" in files[key]["2k"] else None)
            if fmt:
                fp = raw / f"{asset_id}_{key}.{fmt}"
                download_file(files[key]["2k"][fmt]["url"], fp)
                got[key] = fp

    # BaseColor (sRGB)
    Image.open(got["Diffuse"]).convert("RGB").save(dst / f"T_{asset_id}_BC.jpg", quality=92)
    # Normal: flip OpenGL (+Y) -> UE5 DirectX (-Y)
    n_arr = np.asarray(Image.open(got["nor_gl"]).convert("RGB"), dtype=np.uint8).copy()
    n_arr[..., 1] = 255 - n_arr[..., 1]
    Image.fromarray(n_arr).save(dst / f"T_{asset_id}_N_DX.png")
    # Packed linear ORM (R=AO 1.0, G=Roughness, B=Metallic)
    r_arr = np.asarray(Image.open(got["Rough"]).convert("L"), dtype=np.uint8)
    ao_arr = np.full_like(r_arr, 255)
    m_arr = np.full_like(r_arr, 165 if asset_id == "green_metal_rust" else 0)
    Image.fromarray(np.stack([ao_arr, r_arr, m_arr], axis=-1)).save(dst / f"T_{asset_id}_ORM.png")
    if "Displacement" in got:
        Image.open(got["Displacement"]).convert("L").save(dst / f"T_{asset_id}_Height.png")

    print(f"TEX OK: {asset_id} -> {master}", flush=True)
    return {
        "id": asset_id,
        "license": "CC0 1.0 (Poly Haven)",
        "parent_material": master,
        "ue5_destination": ue_dest,
        "maps": {
            "BaseColor_sRGB": f"Textures/PBR/{asset_id}/T_{asset_id}_BC.jpg",
            "Normal_DirectX": f"Textures/PBR/{asset_id}/T_{asset_id}_N_DX.png",
            "ORM_Linear": f"Textures/PBR/{asset_id}/T_{asset_id}_ORM.png",
        },
        "note": "Set ORM sRGB=False (Linear) and Compression=Masks; Normal uses TC_Normalmap.",
    }


def dl_model_gltf_or_blend(asset_id: str, out_root: Path, preferred_res: str = "2k", force_blend: bool = False) -> str:
    files = fetch_json(f"https://api.polyhaven.com/files/{asset_id}")
    fmt = "blend" if force_blend else ("gltf" if "gltf" in files else "blend")
    res = preferred_res if preferred_res in files.get(fmt, {}) else ("1k" if "1k" in files.get(fmt, {}) else "2k")
    node = files[fmt][res][fmt]
    out = out_root / asset_id
    out.mkdir(parents=True, exist_ok=True)
    ext = "gltf" if fmt == "gltf" else "blend"
    dst = out / f"{asset_id}.{ext}"
    download_file(node["url"], dst)
    for rel, inc in node.get("include", {}).items():
        download_file(inc["url"], out / rel)
    msg = f"MODEL OK: {asset_id} ({fmt} {res}, {len(node.get('include', {}))} sidecars)"
    print(msg, flush=True)
    return fmt


def main() -> int:
    for sub in ("HDRIs", "Textures/PBR", "Meshes/PolyHaven_Models", "Meshes/PolyHaven_Trees"):
        (PACK / sub).mkdir(parents=True, exist_ok=True)

    with concurrent.futures.ThreadPoolExecutor(max_workers=4) as ex:
        hfuts = [ex.submit(dl_hdri, h) for h in HDRIS]
        tfuts = [ex.submit(dl_and_convert_texture, t) for t in TEX_MAP]
        cfuts = {mid: ex.submit(dl_model_gltf_or_blend, mid, PACK / "Meshes" / "PolyHaven_Models", "2k", False) for mid in CORE_MODELS}
        trfuts = {mid: ex.submit(dl_model_gltf_or_blend, mid, PACK / "Meshes" / "PolyHaven_Trees", res, True) for mid, (_, _, res) in TREE_MODELS.items()}

        for f in hfuts:
            print(f.result(), flush=True)
        tex_manifest = [f.result() for f in tfuts]
        core_fmts = {mid: f.result() for mid, f in cfuts.items()}
        tree_fmts = {mid: f.result() for mid, f in trfuts.items()}

    # Clean temp raw openGL textures after UE5 conversion
    raw_dir = PACK / "_raw_tex"
    if raw_dir.exists():
        import shutil
        shutil.rmtree(raw_dir)

    manifest = {
        "pack": "THE HOUSE THAT REMEMBERS — UE 5.5 CC0 Asset Pack",
        "source_license": "CC0 1.0 Public Domain (Poly Haven).",
        "hdris": [f"{h}_2k.hdr" for h in HDRIS],
        "textures": tex_manifest,
        "models": [
            {"id": mid, "format": core_fmts[mid], "ue5_destination": dest, "nanite_recommended": nanite, "bundle": "core"}
            for mid, (dest, nanite) in CORE_MODELS.items()
        ] + [
            {"id": mid, "format": tree_fmts[mid], "ue5_destination": dest, "nanite_recommended": nanite, "bundle": "foliage"}
            for mid, (dest, nanite, _) in TREE_MODELS.items()
        ],
    }
    (PACK / "UE5_Import_Manifest.json").write_text(json.dumps(manifest, indent=2), encoding="utf-8")

    guide = """# THE HOUSE THAT REMEMBERS — UE 5.5 Asset Pack Import Guide

All assets are CC0 1.0 Public Domain from Poly Haven, pre-converted for Unreal Engine 5.5.

## Contents
- `HDRIs/` — `kloppenheim_02_2k.hdr`, `aarfontein_night_2k.hdr`
- `Textures/PBR/*/` — 7 scanned 2K PBR sets:
  - `T_*_BC.jpg` (`sRGB = True`)
  - `T_*_N_DX.png` (**DirectX `-Y` normal**, flipped from OpenGL `+Y`)
  - `T_*_ORM.png` (`R=AO, G=Roughness, B=Metallic` — set **`sRGB = False`**, `Compression = Masks`)
  - `T_*_Height.png` (displacement/height)
- `Meshes/PolyHaven_Models/` — 13 core scanned props/rocks/ferns (universal `.gltf` for direct UE 5.5 Interchange import!)
- `Meshes/PolyHaven_Trees/` — `fir_tree_01` & `fir_sapling_medium` (`.blend` sources; export to `.fbx` in Blender 4.2+ for UE 5.5)
- `UE5_Import_Manifest.json` — Exact `/Game/Veyra/...` destination paths & Nanite flags
"""
    (PACK / "IMPORT_GUIDE_UE5.md").write_text(guide, encoding="utf-8")
    print("ALL DOWNLOADS & UE5 CONVERSIONS COMPLETE ->", PACK, flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
