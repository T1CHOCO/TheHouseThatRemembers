# THE HOUSE THAT REMEMBERS — Complete Environment Asset Inventory

> **Inventory Honesty Notice:** **0 assets created, 0 imported, 0 verified in UE5.**  
> No existing project assets, Fab packages, or Blender binaries exist in this workspace yet. Every entry below is marked `PLANNED` and must pass the 10-step verification pipeline before changing status to `VERIFIED`.

---

## 1. Status Definitions

| Status | Meaning |
| --- | --- |
| `PLANNED` | Designed and scoped; not yet sourced, modeled, or imported |
| `SOURCED` | Verified license & downloaded from Fab/Megascans/external library; not yet imported |
| `IN_PROGRESS` | Currently being modeled in Blender or configured in UE5 |
| `IMPORTED` | In `/Game/Veyra/...` with collision and materials assigned; not yet tested in level |
| `VERIFIED` | Placed in final level, collision/LOD/Nanite/streaming/visual QA passed |

---

## 2. Veyra Forest Assets

| ID | Asset Name | Location | Geo / Nanite Target | Collision | Material Family | Sourcing Strategy | Status |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `ENV_FOR_001` | Scots Pine (3–4 hero/PCG variants) | Forest, Exterior edge | Nanite off (masked foliage) or UE5.4+ Nanite foliage; 3–4 LODs | Capsule trunk | `M_Master_Wood`, `M_Master_Foliage` | Fab / Quixel scan check; license verify | `PLANNED` |
| `ENV_FOR_002` | Norway Spruce (3–4 variants) | Forest, Ravine rim | Multi-LOD masked needles + wind vertex anim | Capsule trunk | `M_Master_Wood`, `M_Master_Foliage` | Fab / Quixel scan check | `PLANNED` |
| `ENV_FOR_003` | Silver Birch (3 variants) | Clearing edge, Stream | Distinct pale peeling bark + sparse canopy | Capsule trunk | `M_Master_Wood`, `M_Master_Foliage` | Fab / Quixel scan check | `PLANNED` |
| `ENV_FOR_004` | Dead Snags & Broken Branches (6 variants) | Forest floor, Ravine | Nanite Static Mesh (bark + splintered ends) | Simple convex / none (small) | `M_Master_Wood` | Fab scan / Blender tweak | `PLANNED` |
| `ENV_FOR_005` | Exposed Root Clusters (4 variants) | Ravine bank, Trail edge | Nanite Static Mesh | Complex-as-simple off; custom convex | `M_Master_Wood`, `M_Master_Mud` | Fab scan / Custom Blender sculpt | `PLANNED` |
| `ENV_FOR_006` | Fallen Mossy Logs (4 variants) | Forest, Stream crossing | Nanite Static Mesh | Box/Capsule hull | `M_Master_Wood`, `M_Master_Foliage` | Fab scan | `PLANNED` |
| `ENV_FOR_007` | Moss-Covered Boulders & Cliffs (8 variants) | Ravine, Cliff wall | Nanite Static Mesh + tri-planar moss blend | Custom convex hulls | `M_Master_Stone`, `M_Master_WetSurface` | Quixel/Fab Megascans check | `PLANNED` |
| `ENV_FOR_008` | Ferns, Brambles & Forest Shrubs (6 variants) | Understory, Porch edge | Masked foliage cards, Pivot Painter/WPO wind | No collision | `M_Master_Foliage` | Fab / Megascans check | `PLANNED` |
| `ENV_FOR_009` | Forest Grass & Sedge Clumps (4 variants) | Clearing, Road verge | Low-overdraw masked cards, PCG culled | No collision | `M_Master_Foliage` | Fab / Megascans check | `PLANNED` |
| `ENV_FOR_010` | Mushrooms & Fungi Clusters (3 variants) | Logs, Damp roots | Nanite or low-poly carded cluster | No collision | `M_Master_Foliage` / Organic | Fab scan / Blender | `PLANNED` |
| `ENV_FOR_011` | Fallen Leaf Piles & Twig Scatter | Trail, Porch steps | Ground decals + thin scatter meshes | No collision | `M_Master_Foliage`, `M_Master_Mud` | Fab scan / Decal | `PLANNED` |
| `ENV_FOR_012` | Stream Water Surface & Pebble Bed Kit | Ravine | Single-layer water plane + flowmap + foam | No collision (volume for audio/splash) | `M_Master_WetSurface`, `M_Master_Stone` | Custom UE5 material + scan pebbles | `PLANNED` |
| `ENV_FOR_013` | Abandoned 1980s Station Wagon (Hero) | Forest road spawn | Nanite chassis/trim + translucent glass | Multi-hull box/convex | `M_Master_RustedMetal`, `M_Master_Glass`, `M_Master_Fabric` | Licensed Fab asset / Custom Blender | `PLANNED` |
| `ENV_FOR_014` | Abandoned Utility Van (Secondary) | Side turnout near House 17 | Nanite Static Mesh | Multi-hull convex | `M_Master_RustedMetal`, `M_Master_Glass` | Licensed Fab asset / Custom Blender | `PLANNED` |
| `ENV_FOR_015` | Rusted Road Signs ("VEYRA 2 KM", Dead End, Speed) | Access road | Nanite/mid-poly + custom canvas decal textures | Thin box | `M_Master_RustedMetal`, `M_Master_PaintedWall` | Custom Blender + Substance/texture | `PLANNED` |
| `ENV_FOR_016` | Weathered Wooden Electrical Poles & Spline Cables | Access road to House 17 | Nanite pole + spline cable meshes w/ wind sag | Capsule pole | `M_Master_Wood`, `M_Master_RustedMetal` | Custom Blender + UE5 Spline | `PLANNED` |
| `ENV_FOR_017` | Damaged Timber & Wire Fence Kit (4 modules) | Road perimeter, Estate gate | Modular posts, sagging rails, twisted wire | Box hulls | `M_Master_Wood`, `M_Master_RustedMetal` | Custom Blender | `PLANNED` |

---

## 3. House 17 Exterior Assets

| ID | Asset Name | Location | Geo / Nanite Target | Collision | Material Family | Sourcing Strategy | Status |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `ENV_EXT_001` | Modular Brick & Plaster Wall Kit (Straight, Corner, Pilaster, Damaged) | Exterior shell | Nanite Static Mesh w/ real mortar/brick recess | Box walls | `M_Master_Brick`, `M_Master_PaintedWall` | Custom Blender (modular 4m/2m grid) | `PLANNED` |
| `ENV_EXT_002` | Stone Foundation, Crawl Vent & Drainage Apron | Base perimeter | Nanite Static Mesh | Box hulls | `M_Master_Stone`, `M_Master_Concrete` | Custom Blender + scan trim | `PLANNED` |
| `ENV_EXT_003` | Slate Gable Roof Kit, Ridge Caps, Flashing & Missing-Tile Variants | Roofline | Nanite Static Mesh | Simple roof hull | `M_Master_Stone`, `M_Master_RustedMetal`, `M_Master_Wood` | Custom Blender | `PLANNED` |
| `ENV_EXT_004` | Brick Chimneys (2 styles, cracked crown) | Roof | Nanite Static Mesh | Simple box | `M_Master_Brick`, `M_Master_Stone` | Custom Blender | `PLANNED` |
| `ENV_EXT_005` | Gutters, Brackets & Downspout Pipes (cracked/detached) | Eaves & corners | Nanite/mid-poly | None / slim cylinder | `M_Master_RustedMetal` | Custom Blender | `PLANNED` |
| `ENV_EXT_006` | Sash & Casement Window Assemblies (intact, cracked, boarded) | All facades | Nanite frame/mullions + separate glass panes | Frame boxes | `M_Master_Wood`, `M_Master_Glass`, `M_Master_PaintedWall` | Custom Blender | `PLANNED` |
| `ENV_EXT_007` | Hero Entrance Portico & Panelled Front Door | Main entry | Nanite high-detail carving, hardware, transom | Frame + hinged door hull | `M_Master_Wood`, `M_Master_RustedMetal`, `M_Master_Glass` | Custom Blender | `PLANNED` |
| `ENV_EXT_008` | Weathered Wrap-Around Porch, Columns, Railings & Exterior Stairs | Front/side facade | Nanite Static Mesh w/ missing/warped boards | Exact step ramp + box | `M_Master_Wood`, `M_Master_PaintedWall` | Custom Blender | `PLANNED` |
| `ENV_EXT_009` | Damaged Upper Balcony (leaning balustrade, rotted joists) | Upper rear/side | Nanite Static Mesh | Blocked edge / safe hull | `M_Master_Wood`, `M_Master_RustedMetal` | Custom Blender | `PLANNED` |
| `ENV_EXT_010` | Exterior Cellar Bulkhead Doors & Steps | Side yard | Nanite frame + animated hinged leaves | Hinged hulls | `M_Master_RustedMetal`, `M_Master_Concrete` | Custom Blender | `PLANNED` |
| `ENV_EXT_011` | Climbing Ivy & Overgrown Facade Vines (modular clusters) | Walls, Porch, Chimney | Masked foliage cards, subtle WPO wind | None | `M_Master_Foliage` | Fab / Megascans check | `PLANNED` |
| `ENV_EXT_012` | Estate Mailbox, Porch Lantern, Cracked Flowerpots & Debris | Porch / drive | Nanite hero props | Simple boxes | `M_Master_RustedMetal`, `M_Master_Stone`, `M_Master_Glass` | Custom Blender / Fab | `PLANNED` |

---

## 4. House 17 Interior & Impossible Architecture Assets

| ID | Asset Name | Location | Geo / Nanite Target | Collision | Material Family | Sourcing Strategy | Status |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `ENV_INT_001` | Modular Interior Wall, Baseboard, Wainscot & Crown Trim Kit | All rooms | Nanite Static Mesh (2m/4m grid, 3.2m height) | Exact wall boxes | `M_Master_PaintedWall`, `M_Master_Wood` | Custom Blender | `PLANNED` |
| `ENV_INT_002` | Aged Hardwood Plank Floors, Tile Floors & Ceiling Plaster Modules | All rooms | Nanite / flat displaced trim | Flat floor slabs | `M_Master_Wood`, `M_Master_Stone`, `M_Master_PaintedWall` | Custom Blender + scan textures | `PLANNED` |
| `ENV_INT_003` | Grand Wooden Staircase, Newel Posts & Balusters | Entrance hall -> Upper | Nanite Static Mesh | Smooth stair ramp | `M_Master_Wood` | Custom Blender | `PLANNED` |
| `ENV_INT_004` | Interior Hinged Doors (3 wood styles + damaged/swollen variants) | All rooms | Nanite frame, brass handle, separate leaf | Hinged door hull | `M_Master_Wood`, `M_Master_RustedMetal` | Custom Blender | `PLANNED` |
| `ENV_INT_005` | Impossible Corridor Modular Kit (Straight, L-Bend, T-Junction, False Wall, Revolving Panel) | Acts III–IV | Identical anchor pivots for zero-seam swap | Dynamic toggleable | `M_Master_PaintedWall`, `M_Master_Wood` | Custom Blender (strict grid) | `PLANNED` |
| `ENV_INT_006` | Living Room Set (Worn Sofa, Armchairs, Hearth/Mantel, Coffee Table, Rug, Bookshelves) | Living room | Nanite + fabric fuzz / wear masks | Per-prop convex hulls | `M_Master_Fabric`, `M_Master_Wood`, `M_Master_Brick` | Fab scan check / Custom Blender | `PLANNED` |
| `ENV_INT_007` | Kitchen & Dining Set (Cabinetry, Cast-Iron Stove, Sink, Fridge, Dining Table, Chairs, Crockery) | Kitchen, Dining | Nanite + interactive drawers/doors | Multi-hull convex | `M_Master_Wood`, `M_Master_RustedMetal`, `M_Master_PaintedWall` | Custom Blender / Fab | `PLANNED` |
| `ENV_INT_008` | Bedroom Set (Iron/Wood Beds, Mattresses, Nightstands, Dressers, Wardrobes, Mirrors) | 3 Bedrooms | Nanite + interactive drawers & wardrobe door | Multi-hull convex | `M_Master_Wood`, `M_Master_Fabric`, `M_Master_RustedMetal` | Custom Blender / Fab | `PLANNED` |
| `ENV_INT_009` | Bathroom Set (Clawfoot Tub, Pedestal Sink, Toilet, Cracked Mirror Cabinet, Pipes, Towels) | Ground & Upper Baths | Nanite + wet grime decals | Multi-hull convex | `M_Master_Stone`, `M_Master_RustedMetal`, `M_Master_Glass`, `M_Master_Fabric` | Custom Blender / Fab | `PLANNED` |
| `ENV_INT_010` | Window Curtains & Sheers (animated wind/draft) | Windows | Skeletal/Cloth sim or WPO sine-masked sheet | None | `M_Master_Fabric` | Custom Blender + UE5 Cloth/WPO | `PLANNED` |
| `ENV_INT_011` | Clocks (Grandfather, Wall Pendulum, Alarm) | Hall, Study, Bedrooms | Nanite body + separate rotating hand meshes | Simple box | `M_Master_Wood`, `M_Master_RustedMetal`, `M_Master_Glass` | Custom Blender | `PLANNED` |
| `ENV_INT_012` | Framed Photographs, Paintings & Corkboards (swappable timeline textures) | All rooms | Nanite frames + MI texture swap per state | Thin box / none | `M_Master_Wood`, `M_Master_Glass`, `M_Master_PaintedWall` | Custom Blender + bespoke 2D art | `PLANNED` |
| `ENV_INT_013` | Lamps, Chandeliers, Wall Sconces, Books, Papers, Boxes & Household Clutter | All rooms | Nanite hero/mid props + ISM piles | Simple or none | Mixed | Fab scan / Custom Blender | `PLANNED` |
| `ENV_INT_014` | Hidden Research Room Panel & Concealed Bookcase Rig | Upper Study | Animated sliding/pivoting Nanite assembly | Animated hull | `M_Master_Wood`, `M_Master_RustedMetal` | Custom Blender | `PLANNED` |

---

## 5. Underground Research Facility & Final Memory Room Assets

| ID | Asset Name | Location | Geo / Nanite Target | Collision | Material Family | Sourcing Strategy | Status |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `ENV_FAC_001` | Reinforced Concrete Wall, Ribbed Column, Beam & Floor Slab Kit | Facility | Nanite Static Mesh (4m grid, 4m height) | Box hulls | `M_Master_Concrete`, `M_Master_WetSurface` | Custom Blender | `PLANNED` |
| `ENV_FAC_002` | Heavy Steel Bulkhead Doors & Airlock Frames (animated latch wheel) | Entry, Lab, Final Room | Nanite door + handle rig | Hinged/sliding hull | `M_Master_RustedMetal` | Custom Blender | `PLANNED` |
| `ENV_FAC_003` | Industrial Pipe, Valve, Flange & Conduit Tray Kit | Ceilings, Walls | Modular Nanite + spline cable runs | None (overhead) | `M_Master_RustedMetal`, `M_Master_WetSurface` | Custom Blender | `PLANNED` |
| `ENV_FAC_004` | Overhead Electrical Cable Bundles & Hanging Wires | Facility, Final Room | Spline meshes w/ gentle sway | None | `M_Master_RustedMetal` / Rubber | Custom Blender + Spline | `PLANNED` |
| `ENV_FAC_005` | Analog Reel-to-Reel Tape Recording Machines (Hero) | Hidden Study, Facility, Final Room | Nanite chassis + animated spinning reels, VU needles, toggle switches | Box hull | `M_Master_RustedMetal`, `M_Master_Glass`, `M_Master_PaintedWall` | Custom Blender (hero prop) | `PLANNED` |
| `ENV_FAC_006` | CRT Monitors & 1980s Computer Terminals (phosphor screen MI) | Control Room, Lab | Nanite shell + curved emissive glass shader | Box hull | `M_Master_PaintedWall`, `M_Master_Glass`, `M_Master_RustedMetal` | Custom Blender | `PLANNED` |
| `ENV_FAC_007` | Analog Switchboards, Patch Bays & Electrical Breaker Panels | Generator, Control Room | Nanite cabinet + interactive flip breakers & dial needles | Box hull | `M_Master_RustedMetal`, `M_Master_PaintedWall` | Custom Blender | `PLANNED` |
| `ENV_FAC_008` | Industrial Caged Fluorescent & Red Emergency Strobe Fixtures | Facility ceilings | Nanite cage + glass diffuser + emissive MI | None | `M_Master_RustedMetal`, `M_Master_Glass` | Custom Blender | `PLANNED` |
| `ENV_FAC_009` | Sheet-Metal HVAC Ducts, Louvers & Ceiling Grates | Facility | Modular Nanite ducts | None | `M_Master_RustedMetal` | Custom Blender | `PLANNED` |
| `ENV_FAC_010` | Steel Filing Cabinets, Locker Banks & Laboratory Desks | Archive, Lab | Nanite + interactive drawers | Box hulls | `M_Master_RustedMetal`, `M_Master_Wood` | Custom Blender | `PLANNED` |
| `ENV_FAC_011` | Old Scientific Equipment (Oscilloscopes, Glassware, Microscopes, Strip Charts) | Lab, Hidden Study | Nanite hero/mid props | Simple box | `M_Master_Glass`, `M_Master_RustedMetal` | Custom Blender / Fab | `PLANNED` |
| `ENV_FIN_001` | Hybrid Final Memory Room Slice-Wall Kit (Domestic <-> Concrete fusion) | Final Memory Room | Nanite bespoke radial segments | Radial wall hulls | `M_Master_Concrete`, `M_Master_PaintedWall`, `M_Master_Wood`, `M_Master_Brick` | Custom Blender | `PLANNED` |
| `ENV_FIN_002` | Circular Floor Grate, Suspended Tape Ribbons & Fractured Clockwork Rig | Final Memory Room | Nanite grate + animated ribbon curves & pendulums | Flat floor slab | `M_Master_RustedMetal`, `M_Master_Concrete`, `M_Master_Glass` | Custom Blender | `PLANNED` |

---

## 6. Interactive Narrative & Gameplay Props

| ID | Asset Name | Interaction Type | Material Family | Status |
| --- | --- | --- | --- | --- |
| `PRP_INT_001` | Brass & Iron Keys (Porch, Study, Basement, Airlock) | Inspect + Inventory pickup | `M_Master_RustedMetal` | `PLANNED` |
| `PRP_INT_002` | Magnetic Tape Reels (6 numbered narrative reels) | Pickup + Insert into recorder | `M_Master_RustedMetal`, `M_Master_PaintedWall` | `PLANNED` |
| `PRP_INT_003` | Inspectable Photographs & Dossier Notes | Fullscreen/3D orbit inspect + audio cue | `M_Master_PaintedWall` / Paper | `PLANNED` |
| `PRP_INT_004` | Bakelite Light Switches & Pull Cords | Toggle practical light circuit | `M_Master_PaintedWall`, `M_Master_RustedMetal` | `PLANNED` |
| `PRP_INT_005` | Handheld Metal Flashlight (Player gear) | Toggle beam + subtle battery flicker | `M_Master_RustedMetal`, `M_Master_Glass` | `PLANNED` |
| `PRP_INT_006` | Heavy Fuse Cylinders (3x for breaker puzzle) | Pickup + Socket into breaker bay | `M_Master_RustedMetal`, `M_Master_Glass` | `PLANNED` |

---

## 7. Mandatory 10-Step Asset Production Pipeline

Before any asset moves to `VERIFIED`:
1. Search existing `/Game/Veyra` library for reusable modules or instances.
2. Check Fab / Quixel Megascans for photoreal scanned candidates.
3. Verify commercial/project license and redistribution terms; log source URL & license in inventory.
4. Import compatible assets into clean staging folder (`/Game/Veyra/_Staging/`) with correct scale (`1uu = 1cm`, Y-up -> Z-up).
5. Build or kitbash custom geometry in Blender when scans are unavailable or fail architectural consistency.
6. Generate accurate simple/convex collision (disable complex-as-simple on dense Nanite meshes).
7. Assign master material instances with properly packed ORM + DirectX normals + calibrated PBR ranges.
8. Enable Nanite on rigid detailed meshes; configure multi-tier LODs + culling for masked foliage.
9. Verify texture resolution, mipmaps, streaming group, and Virtual Texturing flags.
10. Place in the target playable level; validate silhouette, scale vs. 180 cm player capsule, lighting response, zero floating/clipping, and frame budget.
