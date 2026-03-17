# 01 — Editor Basics

## Learning Objectives

By the end of this chapter you will be able to:

- Navigate the Viewport freely using WASD + right-click.
- Switch between view modes (Lit, Unlit, Wireframe, etc.) to analyze a scene.
- Browse assets in the Content Browser and place actors into a level.
- Move, rotate, and scale objects using the Transform tools.
- Manage actors with the Outliner and Details panels.
- Understand and use the different play modes (PIE, Standalone, Simulate).
- Create and save levels, and understand the concept of sub-levels.

---

## Key Concepts

| Term | Description |
|------|-------------|
| **Viewport** | The main workspace showing the 3D scene |
| **Content Browser** | The panel for browsing and managing project assets |
| **Outliner** | A hierarchy tree of all actors in the current level |
| **Details Panel** | The panel for editing properties of a selected actor |
| **PIE (Play In Editor)** | A mode that runs the game directly inside the editor |
| **Standalone** | A mode that runs the game in a separate window |
| **Simulate** | A mode that runs game logic while still allowing editor controls |
| **Sub-Level** | A child level streamed into a Persistent Level |
| **Snapping** | A feature that aligns movement, rotation, and scale to fixed increments |

---

## Practice Guide

### 1. Viewport Navigation

| Control | Action |
|---------|--------|
| **RMB + WASD** | FPS-style movement (Q: descend, E: ascend) |
| **F** | Focus on the selected object |
| **Alt + LMB drag** | Orbit around the selected object |
| **Alt + RMB drag** | Dolly — zoom in/out |
| **Alt + MMB drag** | Panning |
| **Mouse wheel** | Zoom in/out (also changes movement speed) |
| **RMB + Mouse wheel** | Adjust movement speed |

> **Tip:** In large maps, hold RMB and scroll the mouse wheel up to increase the movement speed for faster navigation.

### 2. Viewport Modes

Change the mode from the **View Mode** dropdown at the top-left of the Viewport.

| Mode | Description | Use Case |
|------|-------------|----------|
| **Lit** | Default view with lighting applied | General work |
| **Unlit** | Lighting removed; shows only material colors | Debugging lighting issues |
| **Wireframe** | Shows only the wireframe | Checking mesh density |
| **Detail Lighting** | Shows only lighting information | Debugging lightmaps and shadows |
| **Lighting Only** | Renders lighting only (white materials) | Reviewing light placement |
| **Buffer Visualization** | Visualizes GBuffer data | Debugging shaders |

### 3. Using the Content Browser

1. Press **Ctrl+Space** or click the Content Browser tab at the bottom to open it.
2. Browse folders in the tree on the left.
3. Type an asset name in the search bar at the top, or click the **Filters** button to filter by type (Static Mesh, Material, Blueprint, etc.).
4. **Double-click** an asset to open its editor (Material Editor, Blueprint Editor, etc.).
5. **Drag & drop** an asset into the Viewport to place it in the level.

#### Common Asset Types

| Icon Color | Asset Type | Description |
|------------|------------|-------------|
| 🔵 Blue | Blueprint | Blueprint class |
| 🟢 Green | Static Mesh | Static 3D model |
| 🟠 Orange | Material | Material / Material Instance |
| 🔴 Red | Texture | Texture image |
| 🟡 Yellow | Level (Map) | Level file (.umap) |

### 4. Placing Actors

1. Open the **Place Actors** panel from the top menu (if missing, go to Window → Place Actors).
2. Browse actors by category:
   - **Basic**: Cube, Sphere, Cylinder, and other primitives
   - **Lights**: Directional Light, Point Light, Spot Light, Rect Light
   - **Cinematic**: Camera Actor, Cine Camera
   - **Visual Effects**: Particle System, Fog
3. **Drag & drop** the desired actor into the Viewport.

### 5. Transform Tools

| Shortcut | Tool | Description |
|----------|------|-------------|
| **W** | Translate | Move along the XYZ axes |
| **E** | Rotate | Rotate around the XYZ axes |
| **R** | Scale | Resize along the XYZ axes |
| **Space** | Cycle tools | Cycle through W → E → R → W |

#### Snapping

- Click the **grid icon** at the top of the Viewport to toggle snapping on and off.
- Translation snap: 1, 5, 10, 50, 100 units
- Rotation snap: 5°, 10°, 15°, 45°, 90°
- Scale snap: 0.25, 0.5, 1.0 multipliers

> **Tip:** Enabling snapping during level design helps you align objects neatly. Press the **End** key to drop an object onto the surface below it.

### 6. Outliner & Details Panel

#### Outliner

- Displays all actors in the level as a tree.
- Drag an actor onto another to make it a **child** (parent-child relationship).
- Toggle the eye icon (👁) to show/hide actors in the Viewport.
- Use the search bar to quickly find actors by name.
- Create **folders** to organize actors into groups (right-click → Create Folder).

#### Details Panel

- Shows all properties of the selected actor.
- **Transform**: Location, Rotation, Scale
- **Components**: List of components attached to the actor
- Use the search bar next to property names to quickly find a specific field.
- Click the **lock icon** to pin the panel so it keeps showing the current actor's details even when you select something else.

### 7. Play Modes

| Mode | Shortcut | Description |
|------|----------|-------------|
| **Play In Editor (PIE)** | Alt+P | Play directly in the editor Viewport |
| **Standalone Game** | (dropdown) | Run the game in a separate window (independent of the editor) |
| **Simulate** | Alt+S | Run game logic + retain editor controls |

- Exit PIE: **Esc** or **Shift+Esc**
- Editor controls during PIE: press **Shift+F1** to release the mouse → **F8** to eject (unpossess)

### 8. Level Basics

#### Creating and Saving a Level

1. Go to **File → New Level** (Ctrl+N) to create a new level.
2. Choose from **Empty Level**, **Default**, or **Time of Day**.
3. Save with **Ctrl+S** (saved as a `.umap` file under the Content folder).

#### Sub-Levels (Level Streaming)

1. Open the **Window → Levels** panel.
2. Use **Levels → Add Existing** or **Create New** to add a sub-level.
3. Sub-levels can be loaded and unloaded independently.
4. In an RPG, separating dungeons, towns, etc. into sub-levels saves memory and reduces load times.

> **Production pattern:** The Persistent Level stays loaded at all times and holds gameplay logic and player spawn points. Heavy assets like terrain and buildings are split into sub-levels.

---

## Checklist

- [ ] Can navigate the Viewport freely with WASD + RMB.
- [ ] Can focus on an object with the F key.
- [ ] Can orbit around an object with Alt + LMB.
- [ ] Tried switching between Lit / Unlit / Wireframe view modes.
- [ ] Can search and filter assets in the Content Browser.
- [ ] Placed a Static Mesh, Light, and Camera in a level.
- [ ] Used W, E, R keys to translate, rotate, and scale objects.
- [ ] Know how to toggle snapping on and off.
- [ ] Searched for actors and organized them into folders in the Outliner.
- [ ] Modified properties in the Details panel.
- [ ] Ran PIE, Standalone, and Simulate modes.
- [ ] Created a new level and saved it.
- [ ] Can explain the concept and purpose of sub-levels.
