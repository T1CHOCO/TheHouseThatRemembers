# THE HOUSE THAT REMEMBERS — Technical Implementation & QA Plan

> **Status:** PLANNING SPECIFICATION ONLY — no UE5 project, C++ code, Python automation, or playable build has been created or tested yet.

---

## 1. Environment Readiness & Hardware Gate (Current Audit)

An inspection of this workstation on **2026-12-30** established:

| Check | Found on This Machine | Required for AAA UE5 Production | Gap |
| --- | --- | --- | --- |
| Existing `.uproject` | None found in `/home/t1choco` | Valid UE 5.4 / 5.5+ project | Missing |
| Unreal Engine 5 Editor | Not installed | UE 5.4 / 5.5+ (`UnrealEditor`) | Missing |
| Blender | Not installed | Blender 4.x+ for custom hard-surface/env assets | Missing |
| GPU | AMD Mullins (Radeon R2/R3 integrated) | RTX 3080/4070+ or RX 7800 XT+ (`12–16 GB` VRAM) | Cannot run Nanite/Lumen/VSM |
| System RAM | `6.7 GiB` total (`3.1 GiB` available) | `32 GiB` min / `64 GiB` recommended | Severe shortfall |
| CPU | `4` cores | `8–16` cores recommended for shader compile | Slow builds |
| Disk Free (`/home`) | `28 GiB` available | `150–250 GiB+` NVMe (UE5 + Megascans + DDC) | Insufficient |

**Conclusion:** Implementation, asset import, lighting, shader compilation, profiling, and runtime QA **cannot** be executed on this workstation. Actual UE5 build execution requires either a capable local workstation or a remote Windows/Linux build machine.

---

## 2. UE5 Project & Content Structure

```text
TheHouseThatRemembers/
├── Config/                      # Scalability, Rendering, EnhancedInput, PhysicsMaterials
├── Docs/                        # This production documentation suite
├── Source/
│   ├── THRR_Core/               # GameInstance, Save/State, Audio helpers
│   ├── THRR_Architecture/       # MemoryStateDataAsset, ModularBay, DoorPortal, ShiftSubsystem
│   └── THRR_Interaction/        # InteractableComponent, PlayerController, Flashlight, Inventory
└── Content/Veyra/
    ├── Maps/                    # WP_VeyraMain, LI_H17_GF, LI_H17_UF, LI_Swap_*, LI_Facility, LI_FinalMemory
    ├── Materials/               # Masters/ (11 families), Functions/, Instances/, Decals/, MPC_WorldState
    ├── Environments/            # Forest/, House17_Ext/, House17_Int/, Facility/, FinalRoom/
    ├── Props/                   # Hero/, Furniture/, Clutter/, Story/, Interactive/
    ├── PCG/                     # Graphs/ (PCG_VeyraForest, PCG_TrailDebris, PCG_RockEdge)
    ├── VFX/                     # Niagara/ (Rain, RoofDrips, DustMotes, Sparks, TapeFlutter)
    ├── Audio/                   # MetaSounds/, Ambience/, Foley/, TapeRecordings/, Reverb/
    ├── Blueprints/              # Character, Doors, Breakers, Recorders, Puzzles
    └── _Staging/                # Unverified imports prior to passing 10-step checklist
```

---

## 3. Core Technical Systems Design

### 3.1 Impossible Architecture System (`THRR_Architecture`)
- **`UMemoryStateDataAsset`**: Defines era tag (`Baseline`, `Corrupted`, `Echo`, `Convergent`), `MPC_WorldState` corruption scalar, light mood preset, audio snapshot, and active `LI_Swap_*` sublevel table.
- **`UArchitectureShiftSubsystem` (`UWorldSubsystem`)**: Deterministic directed graph controller—no random teleports.
- **`ADoorPortalTrigger` & `AModularBay`**:
  - Modular corridor bays snap on an exact `400 cm` world grid (`0 mm` seam tolerance).
  - Swaps only fire when: (a) connecting door is closed, OR (b) player camera frustum is fully occluded around a `90°` L-bend (`!WasRecentlyRendered()` + dot-product check).
  - Uses pre-loaded/hidden `Level Streaming` instances toggled cleanly without frame hitches.
  - Updates `Dynamic` NavMesh bounds (if AI/shadow cues are used), reverb volumes, and light group visibility atomically.

### 3.2 Interactive Environment Framework (`THRR_Interaction`)
- **Enhanced Input (`IMC_Exploration`):** Move, Look, Sprint/Breath, Crouch, Interact (`E`), Toggle Flashlight (`F`), Inspect Rotate/Zoom, Put Down/Close.
- **`IInteractableInterface` + `UInteractableComponent`:** Single clean contract supporting:
  - Hinged/sliding doors & drawers (physical curve timeline + lock key ID check).
  - Collectible keys, fuse cylinders, magnetic tape reels.
  - 3D inspectable photographs & dossiers (smooth camera blend to inspection rig).
  - Light switches, pull cords, electrical breaker panels.
  - Hero reel-to-reel tape machines (insert reel -> spinning reels + MetaSound playback + VU needle driver + narrative event trigger).

### 3.3 Underground Power Restoration Graph
- `APowerCircuitManager` links `3` collectible fuses + `1` main breaker throw lever -> sequential light-bank boot timers (`0.2–0.6s` staggered ballast ignite audio/visuals) -> unlocks airlock/containment magnetic latches -> shifts facility `Red Emergency` -> `Restored Fluorescent` mood.

### 3.4 PCG Forest Pipeline (`PCG_VeyraForest`)
- **Input Layers:** Landscape height/slope/normal + Road Spline + Stream Spline + House 17 Clearing exclusion polygon.
- **Hierarchy:**
  1. Canopy pass (`Scots Pine`, `Norway Spruce`, `Silver Birch` — weighted by moisture/elevation, jitter scale `0.78–1.28`, full yaw, slight tilt `±3.5°`).
  2. Deadfall & rock pass (`Dead Snags`, `Mossy Boulders`, `Fallen Logs` near steep slopes/stream edges).
  3. Understory pass (`Ferns`, `Brambles`, `Shrubs`, `Mushrooms` around tree roots/logs via density noise).
  4. Ground micro pass (`Grass`, `Sedge`, `Leaf Scatter` strictly culled `45–80 m` from camera).
- Zero overlap checks inside road/stream masks and porch footprints.

### 3.5 Environmental Animation
- **`MPC_WorldState`:** Global float parameters (`WindIntensity`, `RainIntensity`, `SurfaceWetness`, `MemoryCorruption`) synchronized across foliage WPO, puddles, roof drips, and shifting wallpaper.
- **Niagara GPU Systems:** Ambient rain sheets (localized bounding box attached to player), roof-eave drip splines, window-shaft dust motes, intermittent electrical panel arc sparks, mist wisps above ravine stream.
- **Curtains & Cables:** Chaos Cloth or lightweight WPO breeze sine-modulation.
- **Clocks & Tape Reels:** Deterministic Timeline/Tick transforms driven by current `MemoryState` (slowing/reversing clock hands during `Corrupted`/`Echo` beats).

---

## 4. Scalability, Performance & Optimization Targets

**Primary Target:** `60 FPS @ 1440p` (`TSR Quality 67%`) on recommended PC hardware (`RTX 3080 / RX 7800 XT` class, `12+ GB VRAM`).

| Preset | Lumen GI / Refl. | Shadows | Volumetric Fog | PCG Grass Cull | Textures / Pool |
| --- | --- | --- | --- | --- | --- |
| **Low** | Screen-Space / Fallback GI | Shadow Maps (Med) | Reduced grid | `30 m` | `2048 MB` |
| **Medium** | Lumen SWRT (Half Res) | VSM (Standard) | Standard | `45 m` | `3072 MB` |
| **High (Target)** | Lumen SWRT | VSM (High) | High (Zone-clamped) | `65 m` | `4096 MB` |
| **Epic** | Lumen HWRT (optional) | VSM (Epic) | High | `85 m` | `6144 MB` |
| **Cinematic** | Lumen HWRT + High TSR | VSM (Max) | Max | `110 m` | `8192 MB` |

**Optimization Guardrails:**
- World Partition cell streaming + HLOD proxies for distant forest ring.
- Explicit Max Draw Distance & PCG culling on grass, ferns, leaf scatter, and interior micro-clutter.
- Strict collision simplification (never complex-as-simple on Nanite props).
- Regular Unreal Insights captures checking `GameThread`, `RenderThread`, `GPU`, shader complexity, VSM page pressure, and texture streaming pool overcommit.

---

## 5. Staged Production Milestones & Exit Criteria

| Stage | Scope | Mandatory Exit Gate |
| --- | --- | --- |
| **Stage 0: Setup** | Provision capable UE5 machine, create repo/Git LFS, `.uproject`, folders, `MPC_WorldState` | Project opens cleanly, compiles C++ modules, version control verified |
| **Stage 1: Greybox & Pacing** | Block out all 5 locations to metric scale + full 30-min walk-through | Playtest confirms proportions, sightlines, 30-min pacing, zero dead ends |
| **Stage 2: Materials & Forest** | Build 11 master materials + `PCG_VeyraForest` + ravine/stream/road | Forest looks dense, non-repetitive, rain/wind animated, `60 FPS` budget |
| **Stage 3: House 17 Build** | Replace all exterior/interior greybox w/ modular assets + bespoke rooms | Zero placeholder cubes, coherent architecture, accurate collisions |
| **Stage 4: Systems & Facility** | Build Facility + Final Room + Impossible Architecture + Interactions + Power puzzle | All room swaps seamless & invisible; power restore, tapes, doors, clues functional |
| **Stage 5: Storytelling & FX** | Place photos, notes, clutter, decals, Niagara FX, MetaSounds, foley | Every room communicates history silently; zero floating/clipping props |
| **Stage 6: Lighting, Profile & QA** | Final lighting pass, scalability presets, Insights profiling, Phase 13 walkthrough | All QA checks pass on packaged build; no regressions |

---

## 6. Phase 13 — Final Quality Control Checklist

Every playable zone must pass all 14 checks **in a packaged/PIE UE5 build** before sign-off:
- [ ] Geometry quality: zero primitive placeholders or unfinished blockout.
- [ ] Texture quality: consistent texel density, crisp hero props, zero blur/overcommit.
- [ ] Material quality: physically valid roughness/metallic, zero flat colors.
- [ ] Lighting consistency: readable darkness, motivated sources, zero leaks across swapped bays.
- [ ] Environmental depth: foreground/midground/background layers framed in every key view.
- [ ] Asset repetition: zero obvious repeated trees, rocks, decals, or UV tiles.
- [ ] Grounding: zero floating, sinking, or visibly interpenetrating props.
- [ ] Collision: smooth stairs, door clearance, zero snag points or escape holes.
- [ ] Asset completeness: every inventory item used is `VERIFIED` and properly licensed.
- [ ] Architectural seams: zero visible gaps, z-fighting, or lighting pops during corridor swaps.
- [ ] Vegetation realism: natural species mix, wind sway, zero card-clipping into interior walls.
- [ ] Performance: meets `60 FPS @ 1440p` High preset target in Unreal Insights capture.
- [ ] Navigation: intuitive sightlines across the entire ~30-minute critical path.
- [ ] Visual continuity: smooth tone transition from Forest -> House 17 -> Facility -> Final Room.
