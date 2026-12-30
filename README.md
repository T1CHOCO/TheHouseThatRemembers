# THE HOUSE THAT REMEMBERS (UE 5.5 Project Scaffold)

> **Build & Verification Status:** **UNCOMPILED / UNVERIFIED.**  
> This scaffold was authored on a Linux workstation without Unreal Engine 5, Blender, or a DX12/Vulkan SM6 GPU (`6.7 GiB` RAM, AMD Mullins iGPU, `28 GiB` free disk).  
> None of the C++ modules, `.uproject` configuration, or UE5 Editor Python scripts have been compiled, opened in Unreal Editor, or runtime-tested yet.

---

## Project Layout

```text
TheHouseThatRemembers/
├── TheHouseThatRemembers.uproject
├── Config/
│   ├── DefaultEngine.ini        # Nanite, Lumen, VSM, TSR, RVT, SM6, 8 PhysicalSurfaces
│   ├── DefaultGame.ini          # Project metadata & cook excludes
│   ├── DefaultInput.ini         # Enhanced Input defaults
│   └── DefaultScalability.ini   # Low / Medium / High / Epic / Cinematic presets
├── Docs/                        # Pre-production design & QA documentation (01–06)
├── Source/
│   ├── THRR_Core/               # EMemoryState, GameInstance, MPC_WorldState subsystem
│   ├── THRR_Architecture/       # Impossible Architecture bays/portals + PowerCircuitManager
│   └── THRR_Interaction/        # Enhanced Input FPS character, flashlight, doors, tape deck
└── Scripts/
    ├── setup_project_structure.py
    ├── create_master_materials.py
    ├── create_map_shells.py
    └── audit_assets.py
```

---

## Setup on a Capable UE 5.5 Workstation

**Recommended Specs:** UE 5.5+, RTX 3080 / RX 7800 XT+ (`12–16 GB` VRAM), `32–64 GB` RAM, `150+ GB` NVMe free, Blender 4.x+.

### 1. Generate Project Files & Compile

**Windows (PowerShell):**
```powershell
& "C:\Program Files\Epic Games\UE_5.5\Engine\Build\BatchFiles\Build.bat" `
  TheHouseThatRemembersEditor Win64 Development `
  -Project="$PWD\TheHouseThatRemembers.uproject" -WaitMutex -FromMsBuild
```

**Linux:**
```bash
"$UE5_ROOT/Engine/Build/BatchFiles/Build.sh" \
  TheHouseThatRemembersEditor Linux Development \
  -Project="$PWD/TheHouseThatRemembers.uproject" -WaitMutex
```

### 2. Initialize Content Folders, `MPC_WorldState`, Materials & Map Shells

Open `TheHouseThatRemembers.uproject` in Unreal Editor, then open **Output Log -> Cmd (Python)** and run in order:

```text
py "<ProjectDir>/Scripts/setup_project_structure.py"
py "<ProjectDir>/Scripts/create_master_materials.py"
py "<ProjectDir>/Scripts/create_map_shells.py"
```

### 3. Next Production Steps (See `Docs/06_Technical_Implementation_Plan.md`)

1. Create Enhanced Input assets (`IMC_Exploration`, `IA_Move`, `IA_Look`, `IA_Sprint`, `IA_Crouch`, `IA_Interact`, `IA_Flashlight`) in `/Game/Veyra/Input/` and assign them in your `BP_THRRPlayerCharacter` child Blueprint.
2. Source/scan licensed assets via Fab/Megascans and model custom House 17 / Facility / Final Room kits in Blender into `/Game/Veyra/_Staging/`.
3. Wire `M_Master_*` material functions (`MF_Weathering_RainWetness`, `MF_Wind_Foliage`, `MF_MemoryState_Corruption`, etc.) and build `PCG_VeyraForest`.
4. Run `Scripts/audit_assets.py` before moving assets out of staging or completing Phase 13 QA.

---

## CC0 Photogrammetry Assets & Preview Videos

- `Renders/THRR_Photoreal_Showcase_HD.mp4` (`1280×720`, `24 fps`) — Blender 4.2 Cycles CUDA+OIDN showcase built from CC0 Poly Haven scans (not UE 5.5 gameplay).
- `Renders/THRR_T4_Preview.mp4` (`854×480`, `16 fps`) — Earlier procedural Cycles T4 blockout preview.
- Run `python3 Scripts/fetch_polyhaven_ue5_pack.py` to download the CC0 Poly Haven HDRIs, 2K scanned PBR sets (converted to DirectX `-Y` normals + packed `ORM`), and scanned 3D models into `UE5_AssetPack/` (gitignored).

## Documentation Index

- [World Design Document](Docs/01_World_Design_Document.md)
- [Environment Asset Inventory](Docs/02_Environment_Asset_Inventory.md)
- [Level Layout](Docs/03_Level_Layout.md)
- [Material Production Plan](Docs/04_Material_Production_Plan.md)
- [Lighting Plan](Docs/05_Lighting_Plan.md)
- [Technical Implementation & QA Plan](Docs/06_Technical_Implementation_Plan.md)
