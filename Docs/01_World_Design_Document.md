# THE HOUSE THAT REMEMBERS — World Design Document

> **Project Status:** PRE-PRODUCTION PLANNING ONLY  
> **Engine Target:** Unreal Engine 5 (UE 5.4 / 5.5+)  
> **Runtime Status:** No `.uproject`, playable level, or imported 3D assets exist in this workspace yet.  
> **Current Machine Readiness:** Not capable of UE5 editor/rendering (see `06_Technical_Implementation_Plan.md`, Section 1).

---

## 1. High Concept & Design Pillars

**Genre:** First-person photorealistic psychological horror (~30 minutes playable duration)  
**Setting:** **Veyra**, a remote, fog-choked temperate forest settlement housing the abandoned **House 17** estate and a concealed **Underground Research Facility**.  
**Premise:** House 17 and the facility beneath it record, cross-reference, and re-manifest human memories alongside contradictory future events. As the player moves deeper, rooms silently reconfigure around recorded timelines—changing dates, relocating personal artifacts, looping corridors, and pulling the estate closer to the subterranean experiment that broke it.

### Core Visual & Craft Pillars

1. **Tactile Photorealism (Real Abandoned Place, Not a Game Set):** Every room reflects real construction logic—stud spacing, foundation drainage, roof flashing, sagging floorboards, service conduits, plaster water damage, and grounded clutter with believable usage paths.
2. **Guided Darkness & Atmospheric Tension:** Contrast cold overcast forest moonlight against fragile warm interior bulbs and stark red emergency lighting. Darkness builds dread without obscuring navigation.
3. **Architectural Uncanny (Physical Continuity Before Horror):** Impossible geometry only terrifies if the baseline house feels completely authentic first. Room shifts must happen through seamless modular transitions, never abrupt teleportation pops.
4. **Silent Storytelling:** Diaries, contradicting dates on calendars/photographs, unfinished reel-to-reel recordings, and displaced household objects carry the narrative without exposition dumps.

### Strict Anti-Patterns (Zero-Tolerance Rules)

Never ship any of the following in playable levels:
- Primitive cubes/boxes as permanent architecture or props.
- Flat landscape planes without ravine, creek, ridge, and erosion sculpting.
- Repeated identical tree silhouettes, uniform scale, or grid-like foliage placement.
- Low-poly horizon mountains or unblended sky seams.
- Flat single-color materials or obvious tiling UV patterns.
- Empty rooms lacking structural trim, micro-clutter, or lived-in history.
- Floating meshes, interpenetrating props, or z-fighting decals.
- Unfinished blockout geometry past Stage 1 exit gate.
- Excessive bloom, vignette, chromatic aberration, or artificial sharpening.

---

## 2. 30-Minute Narrative & Pacing Arc

| Act | Location | Est. Time | Player Objective | Environmental & Horror Progression |
| --- | --- | --- | --- | --- |
| **Act I: Approach** | Veyra Forest | 00:00 – 05:00 | Follow the damaged access road past the stalled vehicle to House 17 | Dense drizzle, wind-swayed canopy, cold moonlight, distant warm porch beacon. Subtle clue: road sign date conflicts with car inspection sticker. |
| **Act II: Threshold** | House 17 Exterior | 05:00 – 09:00 | Circle the grounds, restore gate/porch latch, locate front or side key | Architectural reveal across the clearing. Overgrown masonry, broken balcony, wet mud puddles mirroring moonlight, dripping eaves, creaking fence. |
| **Act III: Domestication & Doubt** | House 17 Interior (Baseline 1978) | 09:00 – 17:00 | Explore ground & upper floors, recover 3 clue artifacts & basement key | Authentic abandoned mansion. Family photos, dining table frozen mid-meal, attic/study notes. First subtle anomaly: a hallway photograph changes subject after exiting the bathroom; a door opens into the wrong wing. |
| **Act IV: Fractured Architecture** | House 17 Interior (Corrupted 1994 / Echo 2007) | 17:00 – 21:00 | Navigate looping corridors & uncover the hidden research room | Modular corridors silently reconnect behind closed doors. Lighting shifts warmer/colder by zone. Clock hands run backward; basement hatch manifests inside a bedroom wardrobe or altered stairwell. |
| **Act V: Below Veyra** | Underground Research Facility | 21:00 – 27:00 | Restore breaker power, activate CRT terminals & analog tape recorders | Transition from rotting timber to brutalist wet concrete, pipes, cables, and emergency red light. Power restoration snaps lights to harsh buzzing fluorescents. Recordings reveal the house is a spatial memory anchor. |
| **Act VI: Convergence** | The Final Memory Room | 27:00 – 30:00 | Trigger the final reel-to-reel playback & confront the timeline splice | Hybrid room fusing domestic House 17 wall segments with exposed concrete, suspended magnetic tape loops, and fractured clockwork. Multiple memory states collide across lighting beats before quiet fade-out. |

---

## 3. Five Interconnected Locations

### 3.1 Veyra Forest
- **Atmosphere:** Remote Pacific-Northwest / Northern European temperate rain forest at late autumn dusk/night.
- **Physical Character:** Deep wet ravine, rocky gravel road decaying into mud ruts, shallow flowing stream with mossy banks, natural cliff walls blocking outer traversal naturally, deadfall timber, ferns, wild mushrooms, rotting utility poles with sagging power lines, abandoned vehicles, rusted signage, damaged wire/timber fences.
- **Key Sightlines:**
  - Spawn bend frames the abandoned station wagon headlights (dead) and sagging telephone lines leading downhill.
  - Ravine footbridge/culvert opens a framed corridor framing House 17's gabled silhouette against mist and pale moonlight.

### 3.2 House 17 Exterior
- **Architectural Style:** Late-19th / early-20th-century two-story brick-and-plaster manor with steep slate gable roof, twin brick chimneys, weathered wrap-around porch, decayed upper balcony, stone foundation, clogged gutters/downspouts, exterior cellar bulkhead, and encroaching ivy.
- **Grounds:** Overgrown circular gravel drive, cracked concrete drainage apron, collapsed garden shed wall, stone boundary steps, dense perimeter pines that keep the sky moody and enclosed.

### 3.3 House 17 Interior
- **Spatial Program:**
  - **Ground Floor:** Entrance hall with grand stair, living room (hearth & bay window), dining room, kitchen + pantry, half-bathroom, exterior/mudroom transition, storage room, concealed basement stair access.
  - **Upper Floor:** Central gallery landing, master bedroom, child's bedroom, guest/study bedroom, full bathroom, access to damaged exterior balcony, **hidden research room** behind movable wood paneling/bookcase.
- **Lived-In Storytelling:** Family photographs showing slight temporal edits, stacked newspapers with impossible years (1978, 1994, 2007, 2029), half-packed suitcases, overturned teacup with dried ring stain, pencil tally marks inside the storage closet, dust outlines where missing frames once hung.

### 3.4 Underground Research Facility
- **Architectural Style:** 1970s–1980s cold-war-era subterranean concrete bunker built directly beneath House 17's foundation.
- **Spatial Program:** Concrete descent stairwell & heavy bulkhead airlock, main corridor spine with exposed conduit trays, generator/switchboard bay, control & observation room (CRT bank + one-way mirror wall), tape archive & storage vault, scientific laboratory benches, containment/transition airlock leading to the Final Memory Room.
- **Sensory Contrast:** Claustrophobic, angular, wet concrete drips, rusted pipe flanges, buzzing ballast tubes, magnetic tape hiss, mechanical breaker clunks.

### 3.5 The Final Memory Room
- **Concept:** The spatial core where House 17's domestic structure and the facility's instrumentation intersect.
- **Composition:** Circular sunken concrete floor with central steel grate and drainage, ringed by three alternating architectural slice-walls (1978 floral plaster + wainscot, 1994 stripped brick/scorch, 2007/lab concrete + cable conduits). Centerpiece houses an analog master reel-to-reel console intertwined with suspended magnetic tape ribbons, shattered pendulum clock components, and angled observation glass.
- **Climax Motion:** As playback advances, room lighting transitions cleanly between warm domestic memory, harsh laboratory exposure, and stark moonlit void.

---

## 4. Memory State Matrix (Temporal Architecture Logic)

Every modular zone in House 17 and the Final Memory Room references a deterministic **Memory State** (`EMemoryState`):

| State | Era Tag | Wall & Floor Condition | Prop Displacement Rule | Lighting Signature | Audio Signature |
| --- | --- | --- | --- | --- | --- |
| `Baseline` | 1978 | Intact faded wallpaper, dusty hardwood, intact glass | Grounded domestic layout; clean clock faces | Warm tungsten lamps (`2400K`), soft moonlight | Faint rain on slate, ticking clock, house settling |
| `Corrupted` | 1994 | Peeling plaster, water stains, cracked panes, mud tracks | Displaced chairs, tilted frames, swapped photo variants | Flickering `2700K–3600K`, deeper shadows, fog rise | Distant muffled footsteps, reversed tape hiss, creaking beams |
| `Echo` | 2007 | Exposed lath/brick, chalk markings, facility cables piercing trim | Scientific clipboards & numbered evidence tags inside bedrooms | Cool desaturated cyan-grey (`5800K`) + harsh red leaks | Low sub-bass hum (`48Hz`), relay clicks, irregular drips |
| `Convergent` | Undated / Future | Hybrid domestic walls fused with raw reinforced concrete | Suspended tape ribbons, overlapping furniture silhouettes | Dynamic phase cycle (warm -> strobe -> clinical cold) | Layered overlapping recordings resolving into quiet stillness |

---

## 5. Environmental Storytelling Catalogue

| Motif | Placement Examples | Narrative Purpose |
| --- | --- | --- |
| **Contradicting Dates** | Car tax disc (`1994`), mailbox newspaper (`2007`), wall calendar (`Oct 1978`), lab log (`2029`) | Establishes non-linear memory corruption without dialogue |
| **Altered Photographs** | Entrance hall portrait, master bedroom dresser, kitchen fridge | Same room photographed across states; occupants gradually vanish or face away |
| **Personal Belongings** | Child's wooden toy under kitchen table, abandoned spectacles on open dossier, coats by door | Humanizes previous inhabitants before revealing scientific exploitation |
| **Evidence of Observation** | Peepholes in plaster, hidden cable conduit behind baseboards, pencil height marks vs. timestamped tape reels | Hints early that House 17 is wired as a lab instrument |
| **Unfinished Recordings** | Reel-to-reel machines stopped mid-sentence, scribbled timecodes, crossed-out subject numbers | Drives exploration from floor to basement to facility |
| **Recurring Displaced Object** | Brass pocket watch / red coffee mug appearing in unexpected rooms after state shifts | Gives observant players visceral proof that the house is altering around them |

---

## 6. Audio & Weather Progression

- **Weather Curve:** Steady light drizzle & canopy wind (Forest) -> wind gusts + gutter drips + wet splash footsteps (Exterior) -> muffled roof rain + distant timber creaks + ticking clocks (Interior) -> zero rain + echoing concrete drips + 60Hz fluorescent hum + cooling fans (Facility) -> stripped near-silence + magnetic tape flutter (Final Memory Room).
- **Spatial Audio Rules:**
  - Portal-based occlusion/reverb volumes updated automatically whenever modular corridors swap state.
  - Footstep surface physics mapped via UE5 Physical Materials (`PM_Mud`, `PM_Gravel`, `PM_WetWood`, `PM_DryWood`, `PM_Tile`, `PM_Concrete`, `PM_MetalGrate`, `PM_Puddle`).
  - Diegetic directional audio cues (flickering transformer, dripping pipe, ticking clock, distant tape reel) guide navigation organically.
