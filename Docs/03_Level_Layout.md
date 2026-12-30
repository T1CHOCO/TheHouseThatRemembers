# THE HOUSE THAT REMEMBERS — Level Layout & Spatial Architecture

> **Status:** DESIGN SPECIFICATION ONLY (no `.umap` built or verified in UE5 yet).  
> **Coordinate Standard:** Unreal Engine 5 metric (`1 uu = 1 cm`). Player eye height = `165 cm`, capsule = `180 cm tall x 34 cm radius`.

---

## 1. World Scale & Elevation Profile

| Zone | Approx. Footprint | World Elevation (Z) | Transition | World Partition / Streaming |
| --- | --- | --- | --- | --- |
| **Veyra Forest (Playable Basin)** | `450 m × 350 m` (surrounded by `1.5 km` distant vista rim) | `+34 m` (Road ridge) down to `+8 m` (Ravine stream), rising to `+16 m` (Clearing) | Natural forest corridor -> driveway | World Partition Grid (`128 m` cells, HLOD enabled) |
| **House 17 Exterior Grounds** | `80 m × 70 m` | `+16 m` (Foundation plateau) | Front porch, side mudroom, or cellar bulkhead | Same WP region + high-detail hero cell |
| **House 17 Interior — Ground Floor** | `22 m × 18 m` (`3.2 m` ceiling) | `+16.6 m` (Raised above foundation) | Grand stair up / hidden basement stair down | Persistent Level Instance (`LI_H17_GF`) |
| **House 17 Interior — Upper Floor** | `22 m × 16 m` (`3.0 m` ceiling) | `+20.0 m` | Balcony view + hidden research room | Level Instance (`LI_H17_UF`) |
| **Impossible Architecture Swap Pool** | Modular `4 m × 4 m` / `8 m × 4 m` bays | Aligned to `+16.6 m` / `+20.0 m` | Occluded L-bend / closed door portals | Double-buffered Level Instances (`LI_Swap_*`) |
| **House 17 Basement** | `14 m × 10 m` (`2.8 m` ceiling) | `+12.8 m` | Reinforced steel bulkhead descent | Transition cell (`LI_Basement`) |
| **Underground Research Facility** | `58 m × 42 m` (`3.8–4.4 m` ceiling) | `-10 m` to `-14 m` | Heavy elevator/stairwell shaft airlock | Level Instance (`LI_Facility`) |
| **The Final Memory Room** | `18 m` diameter circular chamber (`8.5 m` ceiling) | `-18 m` | Short curved containment tunnel | Isolated climax instance (`LI_FinalMemory`) |

---

## 2. Macro World Flow & Streaming Connections

```mermaid
flowchart LR
    A["Veyra Forest Road (Z+34m)"] --> B["Ravine & Stream Crossing (Z+8m)"]
    B --> C["House 17 Exterior Clearing (Z+16m)"]
    C --> D["House 17 Ground Floor (Z+16.6m)"]
    D --> E["House 17 Upper Floor (Z+20.0m)"]
    E --> F["Hidden Research Room (Z+20.0m)"]
    D -. "Memory State Swap (Looping Corridor)" .-> G["Basement Access (Z+12.8m)"]
    F -. "Timeline Clue Unlocks" .-> G
    G --> H["Facility Airlock & Generator (Z-10m)"]
    H --> I["Control Room, Archive & Lab (Z-12m)"]
    I --> J["Containment Corridor (Z-15m)"]
    J --> K["Final Memory Room (Z-18m)"]
```

---

## 3. Top-Down Spatial Plans

### 3.1 Veyra Forest & Exterior Site Plan (North ↑)

```text
    [Dense Spruce Cliff Ridge — Natural Northern Boundary]
          \ \ \          ~~~~~~~~~~~~~~~~          / / /
    [Ravine Cliffs]     [House 17 Estate]     [Ravine Cliffs]
                        +---------------+
                        |  Rear Garden  |
                   +----+  & Cellar     +----+
                   |    |  Bulkhead     |    |
                   |    |  [HOUSE 17]   |    |  [Utility Van]
                   |    |   Wrap Porch  |    |     [x]
                   |    +------+--------+    |      |
    [Timber Fence] |           |             |      |
       (Broken)    |    [Gravel Loop]        +------+
                   +-----------+-------------------+
                               |  (Sightline Beacon: Porch Lantern)
                        [Stream Culvert / Footbridge]  <~~~ Stream (W to E)
                               |
                        [Electrical Poles + Signs]
                               |
                  [Muddy S-Bend Access Road]
                               |
                  [Abandoned Station Wagon]
                               |
                       [PLAYER SPAWN] (Z +34m)
```

- **Sightline Rule:** From the first bend past the station wagon, the camera never loses an implied path: utility poles -> road sign -> stream culvert -> warm amber porch lantern visible through mist between spruce trunks.

### 3.2 House 17 — Ground Floor Plan (`22 m × 18 m`, `3.2 m` ceiling)

```text
              [Rear Exterior Stairs / Overgrown Yard]
  +-------------------+-------------------+-------------------+
  |                   |                   |                   |
  |     KITCHEN       |    DINING ROOM    |   STORAGE ROOM    |
  |   (5.5 x 6.0m)    |    (6.0 x 6.0m)   |   (4.5 x 6.0m)    |
  |                   |                   |  [Concealed Bsmt  |
  |   [Pantry]        |  [Bay Window]     |   Hatch / Swap]   |
  +--------+----------+--------+----------+----+--------------+
  |        |                   |               |              |
  |  BATH  |     MODULAR CORRIDOR SPINE        |  SIDE ENTRY  |
  | (Half) |  (Impossible Architecture Zone)   |  / MUDROOM   |
  +--------+---------+---------+---------------+--------------+
  |                  |         |                              |
  |   LIVING ROOM    |  GRAND  |         STUDY / PARLOR       |
  |   (7.5 x 7.0m)   |  STAIR  |          (6.5 x 7.0m)        |
  |   [Fireplace]    |   UP    |       [Clue Desk & Clock]    |
  +------------------+--+---+--+------------------------------+
                        |   |
                  [ENTRANCE HALL]
                        |
                [HERO FRONT PORCH]
```

### 3.3 House 17 — Upper Floor Plan (`22 m × 16 m`, `3.0 m` ceiling)

```text
                  [Damaged Rear Balcony]
                           |
  +-------------------+----+----+-----------------------------+
  |                   |         |                             |
  |  MASTER BEDROOM   | GALLERY |        CHILD'S BEDROOM      |
  |   (6.5 x 6.0m)    | LANDING |          (5.5 x 6.0m)       |
  |   [Wardrobe]      |  (L-    |       [Toys / Tally Marks]  |
  |                   |  Bend)  |                             |
  +--------+----------+----+----+--------------+--------------+
  |        |               |                   |              |
  |  MAIN  |  SWAP HALL    |  GUEST / STUDY    |   HIDDEN     |
  |  BATH  |  (Loop Wing)  |  (5.0 x 6.5m)     |  RESEARCH    |
  |        |               |  [Sliding Panel]==|    ROOM      |
  +--------+---------------+-------------------+ (3.5 x 6.5m) |
                                               +--------------+
```

### 3.4 Underground Research Facility & Final Memory Room (`Z -10 m to -18 m`)

```text
      [From House 17 Basement Stair]
                    |
           [HEAVY AIRLOCK DOOR]
                    |
      +-------------+--------------+
      |   GENERATOR / BREAKER BAY  |-----> [Power Restoration Puzzle:
      |       (12 m x 10 m)        |        3x Fuses + Main Throw]
      +-------------+--------------+
                    |
         [MAIN CONCRETE SPINE] (Exposed Pipes, Cable Trays, Emergency Strobes)
          /         |          \
         /          |           \
+---------------+ +--------------+ +---------------------+
| TAPE ARCHIVE  | | CONTROL ROOM | | SCIENTIFIC LAB      |
| (10 m x 8 m)  | | (CRT Bank +  | | (Desks, Glassware,  |
| Steel Racks   | | Switchboard) | | Oscilloscopes)      |
+---------------+ +------+-------+ +----------+----------+
                         |                    |
                  [Interlocked Observation Glass & Access]
                         \                    /
                          +------------------+
                                   |
                       [CONTAINMENT CORRIDOR] (Curved concrete, rising hum)
                                   |
                       ((  THE FINAL MEMORY  ))
                       ((   ROOM  (18m Ø)    ))
                       ((  Hybrid walls +    ))
                       ((  Master Tape Rig   ))
```

---

## 4. Impossible Architecture Engineering Layout

To make House 17 feel genuinely alive **without teleport glitches**, all layout shifts operate inside fixed-anchor `4 m × 4 m` and `8 m × 4 m` bays with guaranteed sightline occlusion:

| Anomaly | Trigger Condition | Occlusion Method | Visible Continuity Guarantee |
| --- | --- | --- | --- |
| **Looping Upper Corridor** | Player reads `1994` note & closes Study door | 90-degree L-bend + closed door cuts frustum | Floorboard seams, trim height, and wallpaper alignment match identical world sockets (`0 mm` offset) |
| **Disappearing Door / Added Wing** | Player turns away >110° or passes through darkened threshold | Portal volume verifies `!WasRecentlyRendered()` or door closed | Ambient lighting dips subtly; audio reverb snaps only after door shuts |
| **Timeline Photo & Prop Swap** | Crossing `State` threshold (`Baseline` -> `Corrupted` -> `Echo`) | Off-camera bay unload/load | Only targeted frames, clocks, and clutter swap; architectural shell holds player position intact |
| **Basement Hatch Manifestation** | Collecting 2nd tape reel in Hidden Research Room | Inside closed Storage Room | Door rattling cue draws player back to discover changed interior |

---

## 5. Dimensional & Navigational Metrics

| Metric | Standard | Notes |
| --- | --- | --- |
| Standard interior door | `100 cm W × 215 cm H` | Comfortable horror framing without snagging capsule |
| Facility bulkhead door | `140 cm W × 230 cm H` | Industrial heaviness; clear sightlines when cracked open |
| Interior corridor width | `180 cm – 240 cm` | Tight tension while allowing smooth strafe/turn-back |
| Facility corridor width | `240 cm – 300 cm` | Room for wall-mounted pipes/cables without shrinking collision lane |
| Stair rise / run | `18 cm` rise / `28 cm` tread | Smooth CharacterMovement step-up (`MaxStepHeight = 45 cm`, smooth ramp collision) |
| Max playable slope (forest) | `<= 32°` | Steeper cliffs serve as organic invisible-wall-free boundaries |
| Min prop spacing | `>= 90 cm` clear lane | Guarantees zero player snagging in dark panic beats |
