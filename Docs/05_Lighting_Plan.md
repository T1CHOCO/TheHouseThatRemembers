# THE HOUSE THAT REMEMBERS — Cinematic Lighting Plan

> **Status:** SPECIFICATION ONLY (no light rigs baked or validated in UE5 yet).  
> **Core Rule:** Lighting is the primary horror camera operator—it shapes silhouettes, hides transitions, creates warmth-vs-dread contrast, and guides navigation without HUD waypoints.

---

## 1. Color Temperature & Contrast Palette

| Zone / Element | Color Temp / Hue | Physical Intensity Guide | Mood & Gameplay Role |
| --- | --- | --- | --- |
| **Forest Moonlight (Key)** | `7200K – 8200K` (desaturated steel-blue) | `0.8 – 1.6 Lux` (stylized moonlit exposure) | Carves tree silhouettes, wet mud specular, ravine fog depth |
| **Forest Sky Fill** | `8500K – 10000K` | Captured SkyLight (`Intensity 0.6`) | Prevents pitch-black voids between pine trunks |
| **House 17 Porch Lantern (Beacon)** | `2400K` (warm amber tungsten) | `350 – 550 Lumens` (localized falloff) | Draws player eye down the ravine toward entry |
| **House 17 Interior Practicals** | `2200K – 2800K` (aged incandescent) | `180 – 450 Lumens` | Fragile islands of domestic comfort & shadow storytelling |
| **Moonlight Window Shafts** | `7000K` | Spot/Rect assist synced to moon vector | Creates diagonal volumetric rays across dust & floorboards |
| **Player Flashlight (IES)** | `5600K` (neutral-cool bulb w/ warm rim) | `650 – 900 Lumens` (tight hot core + wide spill) | Player-controlled exploration tool; dynamic bounce via Lumen |
| **Basement Transition Bulb** | `3800K` (sickly bare bulb) | `220 Lumens`, slow irregular flicker | Signals tonal drop from home to subterranean mystery |
| **Facility Emergency State** | `630nm` deep red (`~1400K`) | `120 – 280 Lumens` pulse + static | Threat, claustrophobia, wet concrete specular crimson |
| **Facility Power Restored** | `4300K – 4800K` (aged cool fluorescent) | `700 – 1100 Lumens` | Harsh clinical exposure—revealing scars & details missed in red |
| **Final Memory Room** | Dynamic `2400K ↔ 4800K ↔ 8000K` | Choreographed Timeline curve | Visualizes converging memory timelines |

---

## 2. Per-Location Lighting Breakdown

### 2.1 Veyra Forest
- Primary Directional Light casts crisp VSM shadows through canopy gaps with subtle cloud-gobo modulation.
- Exponential Height Fog (`Volumetric Fog` enabled, `ViewDistance = 120 m`, low scattering albedo) catches moonlight near the ravine stream and drifts low across mud ruts.
- Subtle red tail-light/hazard reflection hint on the abandoned station wagon fades dead shortly after spawn as a subtle hook.

### 2.2 House 17 Exterior
- Silhouette-first rim lighting from the moon against steep slate gables and chimneys.
- **Single hero warm cue:** The porch lantern gently sways in the wind, throwing moving shadow bars across wet boards, peeling pillars, and reflective rain puddles.
- Dim cold bounce spills from one cracked upper-floor window (visual promise of the Hidden Research Room).

### 2.3 House 17 Interior
- **No uniform ambient fill.** Every room anchors around 1–2 motivated sources: a desk lamp, hearth ember glow, wall sconce, hallway bare bulb, or moonlight through dirty mullioned glass.
- Curtain movement modulates moonlight shafts dynamically across walls and beds.
- **Flicker Language:** Normal old wiring flickers softly (`±12%`); **memory-shift warnings** use brief sharp dropouts synchronized with spatial audio hums.

### 2.4 Underground Research Facility
- **Phase A (Power Off):** Near-darkness carved by intermittent red emergency strobes, glowing oscilloscope/panel LEDs, and the player's flashlight. Wet concrete floor puddles catch elongated crimson reflections leading down corridors.
- **Phase B (Power Restored):** Sequential ballast startup slams harsh buzzing fluorescent tubes on room-by-room from Generator Bay -> Spine -> Control Room -> Lab. Harsh overhead cones accentuate rusted pipes, cables, and cramped shadows beneath desks.

### 2.5 The Final Memory Room
- High-contrast theatrical staging: central overhead spotlight frames the master reel-to-reel console and suspended tape ribbons; low perimeter lights graze the three conflicting wall eras.
- During climax playback, warm tungsten domestic glow cross-dissolves against cold laboratory zenith light until the final tape snaps to silence.

---

## 3. Volumetric, Reflection & Shadow Discipline

- **Volumetric Fog Grid:** Target `ViewDistance` tightly per zone (`120 m` forest, `35 m` interior, `45 m` facility) via Post Process / Fog Volumes to keep GPU cost predictable.
- **Light Shafts / Dust Motes:** Combine volumetric spotlight scattering (`VolumetricScatteringIntensity 2.0–4.5`) with low-count GPU Niagara dust-mote emitters inside window cones only (never room-wide waste).
- **Shadow-Casting Discipline:**
  - Strictly limit simultaneous overlapping movable shadow-casting lights (`<= 2–3` per view corridor inside House 17 and Facility).
  - Non-critical tiny indicator LEDs, CRT glow accents, and bounce fills use `CastShadows = false` or emissive + Lumen GI.
- **Reflections:** Wet puddles, mirrors, glass panes, and damp concrete rely on Lumen Reflections (plus subtle Reflection Captures as fallback for low scalability presets).
- **Light Mobility Policy:** Primary dynamic lighting (flicker, power restoration, door swings, architecture shifts) uses Movable lights + VSM; keep light radius tightly fitted to room bounds to prevent light-leaking through swapped modular bays.
