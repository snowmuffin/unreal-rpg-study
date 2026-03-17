# 02 — Blueprint Fundamentals

## Learning Objectives

By the end of this chapter you will be able to:

- Explain the concept and advantages of Blueprints (Visual Scripting).
- Create a Blueprint Actor class and edit its Event Graph.
- Declare variables, use Get/Set nodes, and expose them to the editor.
- Understand the differences between Functions, Events, and Macros and use each appropriately.
- Use flow control nodes (Branch, Loop, Sequence, Gate).
- Implement inter-Blueprint communication (Casting, Interfaces, Event Dispatchers).
- Practice: Build a door that opens on overlap using a Timeline and sound.

---

## Key Concepts

| Term | Description |
|------|-------------|
| **Blueprint (BP)** | A node-based visual scripting system built on top of C++ |
| **Event Graph** | A graph where you place logic that responds to events |
| **Construction Script** | A script that runs when an actor is created (including in the editor) |
| **BeginPlay** | An event called once when the game starts |
| **Tick** | An event called every frame (use sparingly) |
| **Variable** | A data store within a Blueprint (bool, int, float, string, vector, etc.) |
| **Instance Editable** | Exposes a variable for editing in the Details panel per instance |
| **Function** | Can have a return value; can be Pure (no exec pin) or have an Exec pin |
| **Custom Event** | A user-defined execution flow with no return value; can be Replicated |
| **Macro** | Similar to a function but expanded inline in the graph; supports multiple Exec pins |
| **Casting** | Converts an object to a specific class to access that class's members |
| **Blueprint Interface** | A contract between classes; allows calling functions without Casting |
| **Event Dispatcher** | Observer pattern; calls all bound functions when fired |
| **Timeline** | A special node that interpolates values over time (door opening, fading, etc.) |

---

## Practice Guide

### 1. What Is a Blueprint?

A Blueprint is UE5's **visual scripting system**. You build game logic by connecting nodes with wires.

- **White execution wires**: Represent execution order (left → right)
- **Colored data wires**: Color-coded by data type
  - Red: Boolean
  - Green: Float / Integer
  - Yellow: Vector
  - Pink: String
  - Blue: Object Reference

### 2. Creating a Blueprint Actor

1. Right-click in the Content Browser → select **Blueprint Class**
2. Choose **Actor** as the parent class
3. Name it `BP_MyActor` (the `BP_` prefix is a convention)
4. Double-click to open the Blueprint Editor

#### Blueprint Editor Layout

| Tab / Panel | Description |
|-------------|-------------|
| **Viewport** | Visual arrangement of components |
| **Construction Script** | Graph that runs on creation |
| **Event Graph** | Event-driven logic graph |
| **Components** | List of components added to the actor |
| **My Blueprint** | Lists variables, functions, macros, and event dispatchers |
| **Details** | Properties of the selected node or component |

### 3. Event Graph — Default Events

```
Event BeginPlay ──→ Print String ("Hello RPG World!")

Event Tick ──→ (keep empty; use only when necessary)
```

- **Right-click** on an empty area of the graph to search for and add nodes.
- **Ctrl+drag**: Duplicate a wire
- **Alt+click** a wire: Disconnect it
- **C**: Wrap selected nodes in a comment box

### 4. Variables

1. Click the **+** button in the **My Blueprint** panel to add a variable
2. Select a type: Boolean, Integer, Float, String, Vector, Rotator, Object Reference, etc.
3. Naming conventions: `bIsOpen` (bool), `MaxHealth` (float), `TargetActor` (object ref)

#### Exposing to the Editor

- **Instance Editable** (enable the eye icon): Allows setting a different value per placed instance
- **Expose on Spawn**: Pass an initial value when spawning
- **Category**: Group variables together to organize the Details panel

#### Get / Set

- **Drag** a variable into the graph: creates a Get node (Ctrl+drag for Set)
- Get: Reads data (output pin only)
- Set: Writes data (input pin + exec pin)

### 5. Functions vs Events vs Macros

| Trait | Function | Custom Event | Macro |
|-------|----------|-------------|-------|
| Return value | ✅ | ❌ | ✅ (multiple Exec outputs possible) |
| Exec pins | 1 input / 1 output | 1 input / none | Multiple inputs & outputs |
| Local variables | ✅ | ❌ | ❌ |
| Latent (Delay, etc.) | ❌ | ✅ | ✅ |
| Network replication | ❌ | ✅ (Replicated) | ❌ |
| Callable from other BPs | ✅ | ✅ | ❌ (same BP only) |

> **Guideline:** Use a **Function** when you need a return value, a **Custom Event** for async or replicated calls, and a **Macro** to reuse complex flow control logic.

### 6. Flow Control

| Node | Description | Example |
|------|-------------|---------|
| **Branch** | if/else branching | If `bIsOpen`, close the door; otherwise, open it |
| **Sequence** | Execute multiple pins sequentially | Separate initialization logic in BeginPlay |
| **ForEachLoop** | Iterate over array elements | Process inventory items |
| **ForLoop** | Loop over an integer range | Spawn N enemies |
| **Gate** | Allow/block execution via Open/Close | A trigger that fires only once |
| **DoOnce** | Execute only once | Open a treasure chest |
| **FlipFlop** | Alternate A → B → A | Toggle switch |

### 7. Blueprint Communication

#### A. Casting

```
Get Player Character ──→ Cast To BP_RPGCharacter ──→ Get Health
```

- Pros: Simple and straightforward
- Cons: Creates a hard dependency — changes to one side can break the other

#### B. Blueprint Interface

1. In the Content Browser, create a Blueprint Interface (e.g., `BPI_Interactable`)
2. Define a function signature (e.g., `Interact(AActor* Caller)`)
3. In the consuming BP, add it under Class Settings → Implemented Interfaces
4. Call it using a **Message node** — no Casting needed

#### C. Event Dispatcher

1. In the publisher BP, add an **Event Dispatcher** (e.g., `OnDoorOpened`)
2. In the subscriber BP, use a **Bind Event** node to bind to it
3. When the publisher calls `Call OnDoorOpened`, all subscribers are notified

> **RPG example:** When an enemy dies, call an `OnEnemyDied` dispatcher so the quest system can update its kill count.

### 8. Practice — Building an Interactive Door

Goal: A door that opens automatically when the player approaches (overlap trigger + Timeline + sound).

#### Step 1: Create BP_InteractiveDoor

1. Blueprint Class → Actor → `BP_InteractiveDoor`
2. Add components:
   - **Static Mesh** (`SM_Door`): The door mesh — do not set as Root
   - **Scene Component**: Set as Root (so the door rotates around the pivot)
   - **Box Collision**: The overlap trigger area

#### Step 2: Add Variables

- `bIsOpen` (Boolean, default false)
- `OpenAngle` (Float, default 90.0, Instance Editable)

#### Step 3: Add a Timeline

1. Right-click in the Event Graph → **Add Timeline** → `TL_DoorRotation`
2. In the Timeline editor, add a **Float Track**: `DoorAlpha`
3. Keyframes: (Time=0, Value=0), (Time=1.0, Value=1.0) — set the curve to Ease In/Out

#### Step 4: Event Logic

```
OnComponentBeginOverlap (BoxCollision)
  └─→ Branch (NOT bIsOpen)
        └─→ Set bIsOpen = true
              └─→ TL_DoorRotation (Play from Start)
                    └─→ Update: Set Door Relative Rotation
                         (Lerp: 0° → OpenAngle° around Z axis)
                    └─→ Finished: Play Sound at Location

OnComponentEndOverlap (BoxCollision)
  └─→ Branch (bIsOpen)
        └─→ Set bIsOpen = false
              └─→ TL_DoorRotation (Reverse from End)
```

#### Step 5: Test

1. Place `BP_InteractiveDoor` in the level.
2. Adjust the Box Collision size so the player can reach the trigger area.
3. Run in PIE and move the character near the door.
4. Verify that the door opens smoothly and closes when the player walks away.

---

## Checklist

- [ ] Can explain the concept of Blueprints (visual scripting).
- [ ] Created a Blueprint Actor and opened the Blueprint Editor.
- [ ] Connected a Print String to the BeginPlay event and verified it works.
- [ ] Added a variable and exposed it to the editor with Instance Editable.
- [ ] Can explain the difference between a Function and a Custom Event.
- [ ] Used Branch, Sequence, and ForEachLoop nodes.
- [ ] Accessed another Blueprint's variables via Casting.
- [ ] Understand the concept and usage of Blueprint Interfaces.
- [ ] Created an Event Dispatcher and bound to it.
- [ ] Completed the interactive door that opens and closes on overlap.
- [ ] Implemented a smooth interpolation animation using a Timeline.
