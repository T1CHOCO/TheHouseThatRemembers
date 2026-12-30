# THE HOUSE THAT REMEMBERS — Material Production & Rendering Plan

> **Status:** SPECIFICATION ONLY (no `.uasset` master materials created yet).  
> **Workflow:** Physically Based Rendering (PBR) calibrated for Unreal Engine 5 Lumen + Virtual Shadow Maps + TSR.

---

## 1. PBR Calibration & Texture Standards

| Rule | Specification | Why |
| --- | --- | --- |
| **Albedo / Base Color** | Dielectric range `0.04 – 0.85` sRGB (no pure `#000000` soot or `#FFFFFF` plaster) | Preserves Lumen GI bounce accuracy and prevents crushed blacks |
| **Metallic** | Binary (`0.0` dielectric or `1.0` bare metal), soft transition only at rust/paint edges | Physically valid specular reflection under moonlight & flashlight |
| **Packed Maps** | `T_*_BC` (sRGB), `T_*_N` (DirectX Normal, green `-Y`, Linear), `T_*_ORM` (R=AO, G=Roughness, B=Metallic, Linear) | Cuts texture samplers by ~50% per shader |
| **Texel Density** | Hero Interior Props: `10.24 px/cm` (4K/2K) • Architecture: `5.12 px/cm` (2K–4K) • Distant Terrain: `2.56 px/cm` | Consistent sharpness across camera distances |
| **Anti-Tiling** | Macro noise variation + stochastic rotation or tri-planar projection + vertex-color wear/dampness | Eliminates repeating brick, wood, grass, or concrete grids |

---

## 2. Eleven Master Material Families

Every environment asset must instantiate one of these 11 parent master materials (`MI_<Category>_<Variant>`):

| Master Material | Key Maps & Inputs | Special Shader Features | Target Zones |
| --- | --- | --- | --- |
| `M_Master_Wood` | BC, N, ORM, EdgeWear mask | Grain roughness breakup, vertical damp darkening near floor (`Z` mask), dry-rot vertex blend | Forest trees/logs, House 17 structure, furniture |
| `M_Master_Concrete` | BC, N, ORM, Stain macro | Tri-planar option, rebar/spalling vertex blend, seepage drip streaks, puddle roughness drop | Foundation, Underground Facility, Final Room |
| `M_Master_Brick` | BC, N, ORM, Mortar Height | Parallax Occlusion / Nanite displacement option, efflorescence salt mask, climbing moss Z-blend | House 17 exterior, chimneys, hearth |
| `M_Master_RustedMetal` | BC, N, ORM, Flake mask | Dual-layer painted-to-bare-rust blend, anisotropic option, rainwater rust-streak projection | Facility pipes, bulkheads, cars, gutters, signs |
| `M_Master_Glass` | Dirt/Frost mask, Crack N | Two-layer refraction/dirty specular, thin translucent mode for windows & CRT phosphor curvature | Windows, tubes, bulbs, CRT monitors, lab flasks |
| `M_Master_WetSurface` | Flowmap/Ripples, Depth color | Global `MPC_WorldState` wetness scalar, rain ripple flipbook, dynamic puddle mask (`Z-up` flat faces) | Stream, puddles, wet porch, wet facility slabs |
| `M_Master_Mud` | BC, N, ORM, Gravel blend | Landscape layer blend + RVT hookup, specular mud-slick contrast in tire ruts | Veyra trail, clearing, boot tracks |
| `M_Master_Stone` | BC, N, ORM, Moss mask | Tri-planar cliff projection (zero vertical UV stretching), lichen & top-down moss mask | Ravine cliffs, boulders, roof slate, foundation |
| `M_Master_Foliage` | BC, Alpha, N, Subsurface | Two-sided foliage shading, Pivot Painter/SimpleGrassWind WPO driven by `MPC_WorldState.WindIntensity` | Trees, ferns, grass, ivy, shrubs |
| `M_Master_Fabric` | BC, N, ORM, Fuzz mask | Velvet/cloth sheen (`FuzzyShading`), subtle dust accumulation on upward folds, WPO curtain breeze | Curtains, sofas, mattresses, rugs, towels |
| `M_Master_PaintedWall` | BC, N, ORM, Peel Height | Layered plaster-under-wallpaper vertex paint, water-stain gradient, `MemoryState` tint/decay blend | House 17 rooms, facility painted zones |

---

## 3. Shared Material Functions (`MF_*`)

- **`MF_Weathering_RainWetness`**: Darkens albedo (`×0.55–0.75`), lowers roughness toward `0.06–0.18` on upward-facing exteriors, driven by global `MPC_WorldState`.
- **`MF_Dust_TopDown`**: Projects subtle warm-grey dust accumulation onto horizontal interior surfaces (`VertexNormalWS.Z > 0.6`).
- **`MF_MacroVariation_AntiTile`**: Dual world-aligned Perlin/Voronoi contrast breakup across large walls, floors, and forest ground.
- **`MF_InteriorParallax`**: Cubemap interior mapping for distant/non-enterable attic vents or blocked windows (never used on main playable rooms).
- **`MF_Wind_Foliage`**: Layered gust + high-frequency leaf flutter synced with Niagara wind vectors.
- **`MF_MemoryState_Corruption`**: Smooth scalar (`0.0 -> 1.0`) cross-fading wallpaper stains, color saturation, and subtle mold creep during Acts III–VI.

---

## 4. Decal Strategy

Use deferred mesh/box decals sparingly (strict sort-order & fade distance) to break up every modular seam:
- Ceiling leak rings & vertical plaster seepage streaks.
- Muddy bootprints transitioning from exterior porch into entrance hall.
- Peeling wallpaper corner shadows & picture-frame ghost outlines ("missing photo" dust scars).
- Oil/rust drips under facility pipes, valves, and electrical cabinets.
- Moss/dirt skirt blending where brick foundation meets soil.

---

## 5. Rendering Stack & Post-Processing Discipline

### UE5-Native Features
- **Nanite:** Enabled on static architectural modules, furniture, boulders, cliffs, vehicles, facility hardware, and hero props. Disabled on translucent glass, skeletal meshes, and thin low-overdraw grass cards unless verified under UE 5.4/5.5 Nanite Foliage profiling.
- **Lumen (GI + Reflections):** Software Ray Tracing default for scalability; Hardware Ray Tracing toggle for high/cinematic tiers on RT-capable GPUs.
- **Virtual Shadow Maps (VSM):** Enabled for crisp moonlight foliage shadows, window mullion shafts, and flashlight silhouettes.
- **Virtual Texturing:** Runtime Virtual Textures (`RVT`) for seamless Landscape-to-rock/road blending; Streaming Virtual Textures (`SVT`) for 4K–8K hero asset packs if VRAM exceeds budget.
- **TSR (Temporal Super Resolution):** Primary upscaler (`67–75%` internal resolution on High, `85–100%` on Epic/Cinematic).
- **Sky Atmosphere + Volumetric Fog:** Continuous dusk/night scattering tied to directional moonlight.

### Post-Processing Guardrails (No Artificial Over-Processing)
- Filmic ACES tonemapper (UE5 default) with subtle custom LUT only for gentle cool-shadow / warm-highlight separation.
- **Bloom:** Subtle (`Intensity <= 0.35`, `Threshold >= 1.2`)—only bright practical filaments, strobes, and specular wet glints bloom.
- **Chromatic Aberration:** Off in normal play (`0.0`), capped `<= 0.35` only during brief peak memory-shift pulses.
- **Sharpening:** Minimal (`0.0 – 0.15`), never crunchy.
- **Film Grain:** Very low (`0.08 – 0.14`) to softly band-dither dark gradients without muddying detail.
- **Vignette:** Subtle (`<= 0.25`).
- **Auto-Exposure:** Tight histogram clamp (`MinEV100 = -2.0`, `MaxEV100 = 4.0`, slow speed `1.2 down / 2.0 up`) so dark corners remain moody without going blind or washing out on flashlight bounce.
