# 11 — Level Design in UE5

## Learning Objectives

By the end of this chapter, you will be able to:

- Understand and configure World Partition's grid-based streaming system.
- Use Data Layers to dynamically load/unload content at runtime.
- Build reusable level chunks such as dungeons and buildings using Level Instances.
- Explain the roles and limitations of UE5 rendering technologies like HLOD, Nanite, and Lumen.
- Sculpt terrain and place foliage using the Landscape tools.
- Design a level design workflow suited for an RPG (hub world + dungeon instances).

---

## Core Concepts

### World Partition

| Item | Description |
|------|-------------|
| **Concept** | A system that automatically divides a single large Persistent Level into grid cells and streams only the needed areas |
| **Previous approach** | World Composition (UE4) — required manual sub-level placement and streaming configuration |
| **Activation** | World Settings → World Partition → Enable |
| **Grid cell size** | Adjustable via Grid Size in World Settings (default 12800 units ≈ 128m) |
| **Streaming source** | Based on the player camera position. Customizable via `UWorldPartitionStreamingPolicy` |
| **OFPA** | One File Per Actor — each actor is saved as an individual file, minimizing merge conflicts in team workflows |

> **Key point:** With World Partition, you don't need to manually create sub-levels. When you place actors in the editor, they are automatically assigned to the appropriate grid cell.

### Data Layers

- **Editor-only layers**: Used to toggle visibility during editing (no runtime impact).
- **Runtime Data Layers**: Dynamically activate/deactivate groups of actors based on specific game conditions (quest progress, time of day, etc.).
- Usage examples: placing different NPCs for day/night, showing a destroyed village after quest completion.

```
Data Layer setup:
1. Open Window → World Partition → Data Layers Outliner
2. Click + to create a new Data Layer
3. Select actors → Details → assign to Data Layers
4. Activate/deactivate at runtime via UDataLayerManager in code
```

### Level Instance

| Item | Description |
|------|-------------|
| **Concept** | A feature that places a separate level file as an instance within the current world |
| **Use case** | Create dungeons, building interiors, and repeating structures as independent levels and reuse them in multiple locations |
| **Packed Level Actor** | A wrapper that treats a Level Instance as a single actor. Supports transform translation and rotation |
| **Editing** | Double-click a Level Instance to enter edit mode for that level only |

### HLOD (Hierarchical Level of Detail)

- Replaces groups of distant actors with a single merged mesh, **drastically reducing draw calls**.
- Can be auto-generated alongside World Partition: `Build → Build HLODs`.
- Choose between **Mesh Merge**, **Mesh Simplify**, or **Instancing** in HLOD layer settings.
- Nanite meshes handle LOD internally, so HLOD is less critical, but it doesn't fully replace it.

---

### Nanite — Virtualized Geometry

| Item | Description |
|------|-------------|
| **Principle** | Splits triangles into clusters and selects LOD in real-time based on on-screen pixel count |
| **Advantage** | Maintains performance even when importing meshes with hundreds of millions of polygons. No manual LOD setup required |
| **Activation** | Static Mesh asset → Details → Enable Nanite Support |
| **Limitations** | No skeletal mesh support, no translucent material support, limited World Position Offset |
| **Good for** | Buildings, rocks, terrain, props — static environment meshes |
| **Not suitable for** | Characters, foliage with WPO, translucent effects |

### Lumen — Global Illumination & Reflections

| Item | Description |
|------|-------------|
| **Principle** | Computes indirect lighting and reflections in real-time via software ray tracing |
| **Software mode** | Works on all GPUs. Based on Screen Space + Surface Cache |
| **Hardware mode** | More accurate reflections and GI on GPUs with RT cores. Project Settings → Lumen → Use Hardware Ray Tracing |
| **Advantage** | Real-time GI without lightmap baking. Enables dynamic time-of-day changes |
| **Limitations** | May miss GI for very small details. Has a performance cost |

---

## Hands-On Guide

### 1. Landscape — Terrain Creation

1. Enter **Landscape Mode**: `Shift + 3` or select Landscape from the Modes panel.
2. In the **Create** tab, set the resolution and section size, then generate the terrain.
3. **Sculpt** tools: Raise, Lower, and Smooth the terrain.
4. **Paint** tools: Blend multiple layers (grass, dirt, rock, snow) via materials.

#### Landscape Material Layer Setup

```
Landscape Material:
├── Layer: Grass    (Texture + Normal)
├── Layer: Dirt     (Texture + Normal)
├── Layer: Rock     (Texture + Normal)
└── Layer: Snow     (Texture + Normal)
    → Combined via LandscapeLayerBlend node
```

### 2. Foliage — Vegetation Placement

1. Enter **Foliage Mode**: `Shift + 4`.
2. Drag static meshes into the Foliage palette to add them.
3. Paint on the terrain with the brush — assets are placed as instanced meshes in bulk.
4. Adjust density, scale range, alignment (Align to Surface), etc.

> **Performance tip:** Using Nanite-enabled foliage meshes significantly reduces draw call overhead.

### 3. Lighting Setup

Basic lighting configuration for an RPG outdoor environment:

| Actor | Role |
|-------|------|
| **Directional Light** | The sun. Check Atmosphere Sun Light to link with Sky Atmosphere |
| **Sky Atmosphere** | Physics-based sky rendering (Rayleigh scattering, Mie scattering) |
| **Sky Light** | Captures indirect light from the sky. Recommended to enable Real Time Capture |
| **Exponential Height Fog** | Height-based fog. Enable Volumetric Fog for god rays |
| **Volumetric Cloud** | Physics-based clouds. Links with Directional Light to cast cloud shadows |
| **Post Process Volume** | Tone mapping, bloom, exposure settings. Check Infinite Extent (Unbound) |

### 4. RPG Level Design Workflow

```
RPG World Structure:
┌─────────────────────────────────────────┐
│           Hub World (Open Field)         │
│  ┌─────┐  ┌─────┐  ┌──────┐  ┌──────┐  │
│  │Town │  │Forest│  │Mountain│ │Coast │  │
│  └──┬──┘  └──┬──┘  └──┬───┘  └──┬───┘  │
│     │        │        │         │       │
│  ┌──▼──┐  ┌──▼──┐  ┌──▼───┐  ┌─▼────┐ │
│  │Shop │  │Dun.A│  │Dun.B │  │Dun.C │ │
│  │(LI) │  │(LI) │  │(LI)  │  │(LI)  │ │
│  └─────┘  └─────┘  └──────┘  └──────┘  │
│                                         │
│  LI = Level Instance                    │
│  Fast Travel Points: ★ Town, ★ Forest   │
└─────────────────────────────────────────┘
```

- **Hub World**: A large Persistent Level with World Partition enabled.
- **Dungeons**: Each built as a Level Instance. Loaded when the player enters via an entrance trigger.
- **Fast Travel**: Discovered points are recorded in save data; travel via `OpenLevel` or `PlayerStart` teleportation.

### 5. Performance Optimization Tips

| Technique | Description |
|-----------|-------------|
| **Draw call budget** | Aim for 2000–3000 draw calls or fewer on PC (check with `stat RHI`) |
| **LOD setup** | Always configure LOD groups for non-Nanite meshes. Screen Size-based transitions |
| **Cull distance** | Place `Cull Distance Volumes` to hide small objects beyond a certain distance |
| **Occlusion culling** | Hardware occlusion queries automatically exclude objects behind walls |
| **Texture streaming** | Use Virtual Textures. Be mindful of Streaming Pool Size settings |
| **Profiling** | Analyze bottlenecks with `stat unit`, `stat GPU`, `ProfileGPU` (Ctrl+Shift+,) |
| **HLOD build** | Merges draw calls for distant objects |

---

## Checklist

- [ ] Created a map with World Partition enabled.
- [ ] Adjusted grid cell size to match the project scale.
- [ ] Created at least one Data Layer and tested runtime toggling.
- [ ] Built a dungeon (or building) as a Level Instance.
- [ ] Created basic terrain with Landscape and applied layer painting.
- [ ] Placed trees/grass using the Foliage tool.
- [ ] Set up outdoor lighting with the Directional Light + Sky Atmosphere + Sky Light combination.
- [ ] Enabled Exponential Height Fog + Volumetric Fog.
- [ ] Built HLODs and verified improved performance at distance.
- [ ] Checked draw call count and frame time with `stat unit` / `stat RHI`.
- [ ] Compared performance differences with Nanite / Lumen enabled vs. disabled.
