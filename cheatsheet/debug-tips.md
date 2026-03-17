# UE5 Debugging Tips Cheatsheet

A comprehensive reference of useful debugging techniques for UE5 C++ development.

---

## UE_LOG

### Log Categories

```cpp
// Built-in category
UE_LOG(LogTemp, Display, TEXT("General debug message"));

// Custom category declaration
// ── MyGame.h ──
DECLARE_LOG_CATEGORY_EXTERN(LogMyGame, Log, All);

// ── MyGame.cpp ──
DEFINE_LOG_CATEGORY(LogMyGame);

// Usage
UE_LOG(LogMyGame, Display, TEXT("Custom category message"));
```

### Verbosity Levels

| Level | Description | Shown in Output Log |
|-------|-------------|---------------------|
| `Fatal` | Causes a crash. Critical errors | Always |
| `Error` | Red error text | Always |
| `Warning` | Yellow warning text | Always |
| `Display` | General information | Always |
| `Log` | General information (similar to Display) | Always |
| `Verbose` | Detailed information | Requires `-LogCmds="LogMyGame Verbose"` |
| `VeryVerbose` | Very detailed information | Requires `-LogCmds="LogMyGame VeryVerbose"` |

### Format String Patterns

```cpp
int32 Count = 5;
float HP = 87.5f;
FString Name = TEXT("Warrior");
FName Tag = TEXT("Enemy");
FVector Pos(100.f, 200.f, 300.f);

// Integer
UE_LOG(LogTemp, Display, TEXT("Count: %d"), Count);

// Float
UE_LOG(LogTemp, Display, TEXT("HP: %.1f"), HP);

// FString — must use the * operator
UE_LOG(LogTemp, Display, TEXT("Name: %s"), *Name);

// FName — use ToString() then * operator
UE_LOG(LogTemp, Display, TEXT("Tag: %s"), *Tag.ToString());

// FVector — use ToString()
UE_LOG(LogTemp, Display, TEXT("Pos: %s"), *Pos.ToString());

// bool
UE_LOG(LogTemp, Display, TEXT("Alive: %s"), bAlive ? TEXT("true") : TEXT("false"));
```

> **Warning:** Forgetting the `*` operator when passing an `FString` to `%s` will cause a crash.

### Conditional Log Patterns

```cpp
// Log only under a specific condition
UE_CLOG(CurrentHP <= 0.f, LogMyGame, Warning, TEXT("Character is dead!"));

// Log every N frames (spam prevention)
static int32 FrameCount = 0;
if (++FrameCount % 60 == 0)
{
    UE_LOG(LogTemp, Display, TEXT("Tick check every 60 frames"));
}
```

---

## Screen Messages

Displays messages directly in the editor viewport. Fast iteration and very intuitive.

### Basic Usage

```cpp
if (GEngine)
{
    // Key=-1: displays on a new line each time
    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green,
        TEXT("Hello Screen!"));

    // Key=0: overwrites messages with the same key (useful for tracking values)
    GEngine->AddOnScreenDebugMessage(0, 0.f, FColor::Yellow,
        FString::Printf(TEXT("HP: %.0f / %.0f"), CurrentHP, MaxHP));

    // Key=1: different key = separate line
    GEngine->AddOnScreenDebugMessage(1, 0.f, FColor::Cyan,
        FString::Printf(TEXT("Pos: %s"), *GetActorLocation().ToString()));
}
```

### FString::Printf Formatting

```cpp
FString Msg = FString::Printf(TEXT("Player %s | Lv.%d | HP: %.0f"),
    *PlayerName, Level, CurrentHP);
GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::White, Msg);
```

### Color Convention

| Color | Purpose |
|-------|---------|
| `FColor::Green` | Success, normal operation |
| `FColor::Yellow` | Warning, caution |
| `FColor::Red` | Error, failure |
| `FColor::Cyan` | Position/direction info |
| `FColor::White` | General information |

---

## DrawDebug — Visual Debugging

Draw shapes in 3D space to visualize traces, ranges, AI perception, and more.

### Basic Shapes

```cpp
// Line
DrawDebugLine(
    GetWorld(),
    Start,              // FVector
    End,                // FVector
    FColor::Red,
    false,              // bPersistentLines
    5.f,                // LifeTime (seconds, -1 = permanent)
    0,                  // DepthPriority
    2.f                 // Thickness
);

// Sphere
DrawDebugSphere(
    GetWorld(),
    Center,             // FVector
    Radius,             // float
    12,                 // Segments
    FColor::Blue,
    false,              // bPersistentLines
    5.f                 // LifeTime
);

// Box
DrawDebugBox(
    GetWorld(),
    Center,
    Extent,             // FVector (half-size)
    FColor::Green,
    false,
    5.f
);

// Capsule
DrawDebugCapsule(
    GetWorld(),
    Center,
    HalfHeight,
    Radius,
    FQuat::Identity,
    FColor::Yellow,
    false,
    5.f
);

// Point
DrawDebugPoint(
    GetWorld(),
    Location,
    10.f,               // Size
    FColor::Red,
    false,
    5.f
);

// String (3D text)
DrawDebugString(
    GetWorld(),
    Location,
    TEXT("Spawn Point"),
    nullptr,            // AActor* TestBaseActor
    FColor::White,
    5.f
);
```

### Common Use Cases

```cpp
// Line Trace visualization
FHitResult Hit;
FVector Start = GetActorLocation();
FVector End = Start + GetActorForwardVector() * 1000.f;

bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility);
DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End,
    bHit ? FColor::Red : FColor::Green, false, 2.f);

if (bHit)
{
    DrawDebugSphere(GetWorld(), Hit.ImpactPoint, 10.f, 8, FColor::Red, false, 2.f);
}

// Attack range visualization
DrawDebugSphere(GetWorld(), GetActorLocation(), AttackRange,
    16, FColor::Orange, false, 0.f);  // 0s = displayed for 1 frame only

// AI perception range
DrawDebugSphere(GetWorld(), AILocation, SightRadius, 24, FColor::Yellow, false, -1.f);
DrawDebugSphere(GetWorld(), AILocation, HearingRadius, 24, FColor::Cyan, false, -1.f);
```

### Persistent vs Frame-Only

| Duration Value | Behavior |
|----------------|----------|
| `> 0` | Persists for the specified duration (seconds) |
| `0` | Displayed for 1 frame only (useful when called every frame in Tick) |
| `-1` | Displayed permanently (same as `bPersistentLines = true`) |

> **Tip:** To clear persistent debug shapes, type `FlushPersistentDebugLines` in the console.

---

## Visual Logger

UE5's visual logging system. Records logs, shapes, and histograms along a timeline for later playback.

### UE_VLOG Macros

```cpp
#include "VisualLogger/VisualLogger.h"

// Text log
UE_VLOG(this, LogMyGame, Display, TEXT("State changed to: %s"), *NewStateName);

// Sphere at a location
UE_VLOG_LOCATION(this, LogMyGame, Display, Location, Radius, FColor::Red,
    TEXT("Target: %s"), *TargetName);

// Segment (line)
UE_VLOG_SEGMENT(this, LogMyGame, Display, Start, End, FColor::Green,
    TEXT("Trace"));

// Box
UE_VLOG_BOX(this, LogMyGame, Display, Box, FColor::Blue, TEXT("Bounds"));
```

### Visual Logger Window

1. Editor menu: **Window → Developer Tools → Visual Logger** (or type `VisLog` in the console).
2. Data is automatically collected when running the game in PIE.
3. Click a specific point on the timeline to inspect logs and shapes at that moment.
4. Filter by actor to track the behavior of a specific object.

### Usage Tips

- Particularly useful for AI debugging: trace decision-making processes along a timeline.
- `UE_VLOG` has nearly zero cost when the Visual Logger is turned off.
- Save as a `.vlog` file for offline analysis later.

---

## Console Commands

Open the console with the `~` (tilde) key in PIE or Standalone mode.

### Performance Analysis

| Command | Description |
|---------|-------------|
| `stat fps` | Displays FPS and frame time (ms) |
| `stat unit` | Per-thread time: Game / Draw / GPU / RHIT |
| `stat unitgraph` | Displays the above as a graph |
| `stat gpu` | Time per GPU pass |
| `stat memory` | Memory usage |
| `stat rhi` | Rendering stats: draw call count, triangle count, etc. |
| `stat scenerendering` | Detailed scene rendering stats |
| `stat game` | Game thread tick time |
| `stat particles` | Particle system stats |
| `ProfileGPU` | GPU profiler (Ctrl+Shift+,) |

### Visualization Toggles

| Command | Description |
|---------|-------------|
| `show collision` | Visualize collision volumes |
| `show bounds` | Display actor bounding boxes |
| `show navigation` | Display navmesh |
| `show volumes` | Display volume actors |
| `show staticmeshes` | Toggle static meshes |
| `show skeletalmeshes` | Toggle skeletal meshes |
| `show postprocessing` | Toggle post-processing |
| `viewmode wireframe` | Wireframe mode |
| `viewmode lit` | Return to default lit mode |
| `viewmode unlit` | Unlit mode |

### Gameplay Debugger

Toggle with the `'` (apostrophe) key. Displays gameplay information by category in real-time.

| Category | Content |
|----------|---------|
| **Navmesh** | Navmesh state, paths |
| **AI** | Behavior Tree state, current task |
| **Perception** | AI perception senses (sight, hearing) range |
| **EQS** | Environment Query result visualization |
| **Abilities** | GAS Ability state |

Toggle categories with the number keys (0–9).

### AI Debugging Specific

| Command | Description |
|---------|-------------|
| `ai.debug.nav` | Toggle navigation debug |
| `ShowDebug AI` | Detailed AI info HUD for the selected AI |
| `ShowDebug BehaviorTree` | BT execution state HUD |
| `ShowDebug Perception` | AI perception state HUD |

### Useful Miscellaneous Commands

| Command | Description |
|---------|-------------|
| `slomo 0.5` | Half game speed (slow motion) |
| `slomo 1` | Return to normal speed |
| `pause` | Pause the game |
| `god` | God mode (invincibility) |
| `fly` | Fly mode |
| `ghost` | Fly + no collision |
| `teleport` | Teleport to crosshair location |
| `ce <EventName>` | Call a custom event (Level BP) |

---

## Breakpoint Tips

### Visual Studio / Rider Common

#### Conditional Breakpoint

Stops only when a specific condition is met. Useful for isolating specific cases in functions called thousands of times.

```
Method:
1. Right-click breakpoint → Conditions
2. Enter a condition expression (examples):
   - CurrentHP <= 0         // Only when HP is 0 or below
   - ActorName == "Boss"    // Only for a specific actor
   - FrameCounter > 1000    // After frame 1000
```

#### Data Breakpoint

Stops when the value at a specific memory address changes. Powerful for tracking "who changed this value?"

```
Visual Studio:
  Debug → New Breakpoint → Data Breakpoint
  Address: &MyVariable (or copy the address from the Watch window)
  Byte Count: sizeof(variable)

Rider:
  Run → New Breakpoint → Memory Breakpoint
  Enter the address
```

#### Tracepoint (Log Point)

Outputs a message without stopping the program.

```
Method:
1. Right-click breakpoint → Actions
2. Check "Log a message" or "Continue execution"
3. Enter message: "HP changed to {CurrentHP}"
```

### Blueprint Breakpoints

You can also set breakpoints on nodes in the Blueprint editor.

```
Method:
1. Right-click a BP node → Add Breakpoint (or F9)
2. When running in PIE, execution pauses at that node
3. Inspect variable values in the left panel
4. Step through with F10 (Step Over), F11 (Step Into)
```

> **Tip:** If BP breakpoints don't work, check **Debug → Enable All Breakpoints** in the editor settings.

---

## Recommended Debugging Workflow

```
Problem occurs
    │
    ├─ 1. Check values with UE_LOG / Screen Messages
    │     (Fastest and lightest approach)
    │
    ├─ 2. Visualize spatial info with DrawDebug
    │     (Position, trace, range issues)
    │
    ├─ 3. Inspect AI/Nav with Gameplay Debugger
    │     (AI-related issues)
    │
    ├─ 4. Analyze the timeline with Visual Logger
    │     (Timing, ordering issues)
    │
    ├─ 5. Use IDE breakpoints + debugger
    │     (Value change tracking, callstack analysis)
    │
    └─ 6. Console Commands + stat family
          (Performance issues)
```

---

## Summary Table

| Tool | Purpose | Cost |
|------|---------|------|
| `UE_LOG` | Text log output | Low |
| `AddOnScreenDebugMessage` | Real-time value display on screen | Low |
| `DrawDebug*` | 3D spatial shape visualization | Medium |
| `UE_VLOG` | Timeline recording + playback | Medium |
| `stat` family | Performance profiling | Low |
| Gameplay Debugger | Comprehensive AI/Nav/GAS debug | Low |
| IDE Breakpoint | Execution halt + memory inspection | High (in terms of productivity) |
| BP Breakpoint | Per-node Blueprint debugging | Medium |
