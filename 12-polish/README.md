# 12 — Polish: VFX, Audio, Post-Processing

## Learning Objectives

By the end of this chapter, you will be able to:

- Create RPG-essential effects (spells, heals, level-ups, etc.) using the Niagara particle system.
- Design node-based sounds with MetaSound and integrate them into the game.
- Build a footstep system based on Sound Attenuation and Physical Materials.
- Configure visual effects such as bloom, color grading, and vignette using Post-Processing Volumes.
- Enhance combat impact feel with Camera Shake.
- Apply a comprehensive set of polishing techniques to elevate the overall "feel" of an RPG.

---

## Core Concepts

| Term | Description |
|------|-------------|
| **Niagara** | UE5's next-generation particle system. Built on a three-tier structure: Module, Emitter, System |
| **MetaSound** | A node-based audio engine. Replaces SoundCue and enables procedural sound generation |
| **Sound Attenuation** | Settings for sound falloff based on distance and direction (Inner/Outer Radius, Occlusion) |
| **Post-Processing Volume** | A volume that applies visual post-processing effects to the entire screen or a specific region |
| **Camera Shake** | A system that shakes the camera to convey impact feedback from hits, explosions, etc. |
| **Physical Material** | Defines surface properties. Used to branch footstep sounds and particles by surface type |

---

## Hands-On Guide

### 1. Niagara Particle System

#### Basic Structure

```
Niagara System
└── Emitter 1 (e.g., Fire Core)
    ├── Emitter Spawn      — Emitter initialization
    ├── Emitter Update     — Per-frame emitter logic
    ├── Particle Spawn     — Initial values when a particle is created
    ├── Particle Update    — Per-frame particle logic (forces, color changes)
    └── Render             — Sprite / Mesh / Ribbon rendering
└── Emitter 2 (e.g., Sparks)
    └── ...
```

#### Niagara Workflow

1. **Content Browser → Right-click → FX → Niagara System** to create.
2. Start with **New system from selected emitter(s)** or an empty system.
3. Add emitters: click **+** in System Overview → choose a preset or empty emitter.
4. Add modules to each stack (Spawn, Update, Render) to define behavior.
5. Drag into the level or spawn from code via `SpawnSystemAtLocation`.

#### Common VFX in RPGs

| Effect | Implementation Notes |
|--------|----------------------|
| **Spell casting** | From hand to projectile: charge loop particle → projectile (mesh + trail) → hit (explosion) |
| **Hit sparks** | Short-lived sprite burst + debris mesh particles |
| **Heal aura** | Circular ring at character's feet → translucent sprites rising upward |
| **Level-up burst** | Vertical light beam + circular wave + sparkles |
| **Loot glow** | Bright floating dot particles around the item + point light |

#### Sprite vs Mesh Particles

| Type | Description | Use Cases |
|------|-------------|-----------|
| **Sprite** | A 2D texture that always faces the camera. Lightweight | Sparks, smoke, magic particles |
| **Mesh** | Uses 3D meshes as particles. More realistic but more expensive | Debris, rock fragments, weapon remnants |
| **Ribbon** | A ribbon connecting particle trajectories. Ideal for trail effects | Sword trails, arrow trails, magic traces |

### 2. MetaSound — Next-Gen Audio

#### MetaSound vs SoundCue

| Item | SoundCue (Legacy) | MetaSound |
|------|--------------------|-----------|
| Approach | Node-based mixing/branching | Node-based DSP graph |
| Real-time generation | Not possible | Possible (oscillators, filters, envelopes) |
| Parameters | Limited | Runtime control via input parameters |
| Performance | Average | More efficient audio rendering |

#### MetaSound Basic Workflow

1. **Content Browser → Right-click → Sounds → MetaSound Source** to create.
2. Define external parameters with **Input** nodes (e.g., Pitch, Volume).
3. Play WAV files using the **Wave Player** node.
4. Connect to the **Output** node for the final output.
5. Control at runtime from Blueprint/C++ with `SetFloatParameter`.

#### RPG Audio Applications

| Category | Examples |
|----------|----------|
| **Music** | Layered BGM — crossfade between combat / peace / danger layers |
| **Ambient** | Wind, bird calls, water sounds. Place with Ambient Sound actors |
| **Footsteps** | Sound branching per Physical Material (grass, stone, wood, metal) |
| **Combat** | Weapon swing, hit, block, spell cast sounds |
| **UI** | Inventory open/close, item equip, button click |

### 3. Sound Attenuation — Spatial Audio

- **Inner Radius**: Maximum volume within this range.
- **Outer Radius (Falloff Distance)**: Sound completely fades out beyond this range.
- **Falloff curve**: Choose from Linear, Logarithmic, Natural Sound, etc.
- **Occlusion**: Attenuates sound when behind walls. Determined via trace-based checks.
- **Spatialization**: Provides directional awareness in stereo/surround environments.

### 4. Footstep System (Physical Material-Based)

```
Footstep processing flow:
1. Add AnimNotify to the foot animation ("FootStep")
2. On notify trigger, perform a Line Trace downward from the foot position
3. Extract the Physical Material from the Hit Result
4. Branch sounds + particles based on the Physical Material type
   - PM_Grass  → Grass sound + dust particle
   - PM_Stone  → Stone sound + none
   - PM_Wood   → Wood sound + none
   - PM_Water  → Water sound + splash particle
```

### 5. Post-Processing Volume

#### Key Settings

| Setting | Description | RPG Application |
|---------|-------------|-----------------|
| **Bloom** | Light bleed from bright areas | Magic effects, sun glare |
| **Color Grading** | Color temperature, saturation, gamma, tone curves | Cool tones for dungeons, warm tones for meadows |
| **Vignette** | Darkens screen edges | Apply strongly at low health |
| **Depth of Field** | Background blur (bokeh) | Cutscenes, dialogue scenes |
| **Motion Blur** | Afterimage from movement | Apply lightly during fast movement or dashes |
| **Exposure** | Auto-exposure adjustment | Limit range with Min/Max Brightness |
| **Ambient Occlusion** | Darkens crevices and corners | Enhances realism |

#### Volume Configuration

1. Place a **Post Process Volume** in the level.
2. Check **Infinite Extent (Unbound)** → applies as a global setting across the entire map.
3. To apply only to a specific area, uncheck Unbound and adjust the volume size.
4. Use **Priority** and **Blend Radius** to smoothly transition between multiple volumes.

### 6. Post-Process Material — Custom Screen Effects

You can create materials directly and connect them to a Post Process for special screen effects.

| Effect | Implementation |
|--------|----------------|
| **Hit flash** | Fade screen edges to red. Control intensity with a Scalar parameter |
| **Outline** | Edge detection using Scene Depth / Custom Depth |
| **Desaturation** | Transition screen to grayscale on death |
| **Scan lines** | Sci-fi vision mode (detective mode, etc.) |

Setup: Material Domain = **Post Process** → add to the **Post Process Materials** array of the Post Process Volume.

### 7. Camera Shake — Combat Impact Feel

#### Using UCameraShakeBase

```
Camera Shake application flow:
1. Create a UCameraShakeBase subclass via Blueprint or C++
2. Configure oscillation pattern:
   - Location: amplitude and frequency for X/Y/Z axes
   - Rotation: amplitude and frequency for Pitch/Yaw/Roll
   - FOV change
   - Duration or infinite loop
3. Trigger from gameplay code:
   - PlayerCameraManager->StartCameraShake(ShakeClass, Scale)
```

#### Camera Shake Usage in RPGs

| Situation | Shake Intensity | Duration |
|-----------|-----------------|----------|
| Melee weapon hit | Medium | 0.2–0.3s |
| Critical hit | Strong | 0.3–0.5s |
| Explosion / large spell | Very strong | 0.5–1.0s |
| Earthquake / environmental event | Weak–medium (loop) | Several seconds |
| Taking damage | Weak | 0.1–0.2s |

> **Tip:** Excessive Camera Shake can cause motion sickness. Provide an intensity slider in the options menu.

### 8. Additional Polishing Techniques

| Technique | Description |
|-----------|-------------|
| **Hit stop (frame freeze)** | Freeze game time for 0.05–0.1s on a powerful attack. `UGameplayStatics::SetGlobalTimeDilation` |
| **Controller vibration** | Trigger vibration on hit with `UGameplayStatics::PlayForceFeedback` |
| **UI animation** | Damage number popups, smooth HP bar decrease, item acquisition popups |
| **Sound design** | Layer a low-frequency impact with a high-frequency metallic sound on hit |
| **Slow motion** | Brief slow motion on boss kill, then return to normal speed |
| **Chromatic aberration** | Briefly intensify chromatic aberration on taking damage |

---

## Polishing Checklist (RPG Feel)

Apply the following items one by one to improve the game's "feel."

### Combat

- [ ] Trail effects are visible during weapon swings.
- [ ] Spark / blood particles appear on hit.
- [ ] Camera Shake activates on hit.
- [ ] A brief hit stop (frame freeze) occurs on hit.
- [ ] Spell casting has a three-stage effect: charge → fire → hit.
- [ ] Combat sounds (swing, hit, block) play correctly.

### Character

- [ ] Footstep sounds vary based on surface type.
- [ ] Effects and sound play on level-up.
- [ ] Aura effects are visible during heal/buff.
- [ ] Screen edges flash red on taking damage.
- [ ] Screen gradually transitions to grayscale on death.

### World

- [ ] Loot items have a glow effect.
- [ ] Dialogue/quest icons are displayed above NPC heads.
- [ ] Ambient sounds (wind, birds, water) are naturally placed.
- [ ] BGM transitions based on area/situation.
- [ ] Post-Processing creates distinct atmospheres (color tones) for different areas.

### UI

- [ ] Damage numbers are displayed with popup animations.
- [ ] HP/MP bars decrease smoothly (Lerp).
- [ ] A notification popup appears on item acquisition.
- [ ] UI open/close sounds are present.
