# 06. UI with UMG (Unreal Motion Graphics)

## Learning Objectives

1. Understand the basic structure of a Widget Blueprint (Canvas Panel, Overlay, layout panels)
2. Know the roles and usage of commonly used widgets (Text, Image, ProgressBar, Button, etc.)
3. Use Anchor and Alignment to create responsive UIs that work across various resolutions
4. Inherit from `UUserWidget` in C++ to create an HUD widget and connect it to a Blueprint using `BindWidget`
5. Create a widget from a PlayerController and add it to the viewport

---

## Key Concepts

### 1. Widget Blueprint Basics

A Widget Blueprint is the visual UI design tool in UE5.

**Layout Structure:**
```
[Canvas Panel]  ← Top-level panel, absolute coordinate-based positioning
  ├─ [Overlay]  ← Stacks widgets on top of each other (Z-order)
  │    ├─ Image (background)
  │    └─ ProgressBar (HP)
  ├─ [VerticalBox]  ← Vertical alignment
  │    ├─ TextBlock (level)
  │    └─ TextBlock (gold)
  └─ [HorizontalBox]  ← Horizontal alignment
       ├─ Button (inventory)
       └─ Button (skills)
```

### 2. Commonly Used Widgets

| Widget | C++ Class | Purpose |
|--------|-----------|---------|
| Text | `UTextBlock` | Display text (level, name, values) |
| Image | `UImage` | Icons, backgrounds, portraits |
| Progress Bar | `UProgressBar` | HP bar, stamina bar, XP bar |
| Button | `UButton` | Clickable button |
| Vertical Box | `UVerticalBox` | Arrange children vertically |
| Horizontal Box | `UHorizontalBox` | Arrange children horizontally |
| Overlay | `UOverlay` | Stack children on top of each other |
| Size Box | `USizeBox` | Force a specific size on children |
| Border | `UBorder` | Background color/image + single child |

### 3. Anchor and Alignment — The Key to Responsive Layouts

**Anchor**: Where on the screen to pin the widget's reference point

```
┌──────────────────────────────┐
│ ◆ Top-Left    ◆ Top-Center  ◆ Top-Right    │
│                                              │
│ ◆ Mid-Left    ◆ Center      ◆ Mid-Right    │
│                                              │
│ ◆ Bot-Left    ◆ Bot-Center  ◆ Bot-Right    │
└──────────────────────────────┘
```

**Anchor Placement Patterns for an RPG HUD:**
- HP/Stamina bars → **Top-Left** (pinned to upper-left corner)
- Minimap → **Top-Right**
- Quick slot bar → **Bottom-Center**
- Dialogue UI → **Bottom-Center** (Stretch Horizontal)
- Boss HP → **Top-Center**

**Alignment**: The widget's pivot point — (0,0) = top-left to (1,1) = bottom-right
- If the Anchor is Center and Alignment is (0.5, 0.5), the widget is positioned exactly at the center of the screen

### 4. Creating and Adding Widgets to the Viewport in C++

```cpp
// In PlayerController::BeginPlay()
if (HUDWidgetClass)
{
    HUDWidget = CreateWidget<URPGHUDWidget>(this, HUDWidgetClass);
    if (HUDWidget)
    {
        HUDWidget->AddToViewport();
    }
}
```

- `CreateWidget<T>`: Creates a widget instance (T = UUserWidget subclass)
- `AddToViewport()`: Displays it on screen (ZOrder parameter can specify layering)
- `RemoveFromParent()`: Removes it from the screen

### 5. BindWidget — Connecting C++ and Blueprint

```cpp
UPROPERTY(meta = (BindWidget))
UProgressBar* HPBar;
```

- When using the `BindWidget` meta tag, the Blueprint widget name **must exactly match** the C++ variable name
- A mismatch results in a compile error → catches typos at build time
- The Blueprint widget must have a ProgressBar named `HPBar`
- For optional bindings, use `meta = (BindWidgetOptional)`

### 6. Widget Animations

You can create timeline-based animations in the Widget Blueprint editor:

```
DamageFlash animation example:
  0.0s → Image Opacity: 0.0 (transparent)
  0.1s → Image Opacity: 0.8, Color: Red (red flash)
  0.5s → Image Opacity: 0.0 (transparent again)
```

Playing from C++:
```cpp
UPROPERTY(meta = (BindWidgetAnim), Transient)
UWidgetAnimation* DamageFlashAnim;

// Called on taking damage
PlayAnimation(DamageFlashAnim);
```

---

## Practice Guide

### Step 1: Create a C++ HUD Widget Class
1. Select **Tools → New C++ Class → User Widget** (or inherit from `UUserWidget` directly)
2. Name it `RPGHUDWidget`
3. Example code: `examples/RPGHUDWidget.h`, `examples/RPGHUDWidget.cpp`

### Step 2: Create a Widget Blueprint
1. Content Browser → Right-click → **User Interface → Widget Blueprint**
2. Name it `WBP_HUD`
3. Change the **Parent Class** to `RPGHUDWidget` (Graph → Class Settings)

### Step 3: Build the HUD Layout
1. Add the following widgets inside a **Canvas Panel**:
   - `HPBar` (ProgressBar) — Anchor: Top-Left, green
   - `StaminaBar` (ProgressBar) — Below HPBar, blue
   - `LevelText` (TextBlock) — To the right of the HP bar
   - `GoldText` (TextBlock) — Upper-right corner of the screen
2. Verify that widget names **exactly match** C++ variable names

### Step 4: Display the HUD from the PlayerController
```cpp
// Add to RPGPlayerController.h
UPROPERTY(EditDefaultsOnly, Category = "UI")
TSubclassOf<URPGHUDWidget> HUDWidgetClass;

UPROPERTY()
URPGHUDWidget* HUDWidget;
```

Assign `WBP_HUD` to `HUDWidgetClass` in the Blueprint.

### Step 5: Test Data Binding
1. Call `HUDWidget->UpdateHP(CurrentHP, MaxHP)` whenever the character's HP changes
2. Verify in PIE that the ProgressBar updates in real time

---

## C++ Code Walkthrough

### RPGHUDWidget.h / .cpp (see `examples/`)

**BindWidget Pattern:**
```cpp
UPROPERTY(meta = (BindWidget))
UProgressBar* HPBar;

UPROPERTY(meta = (BindWidget))
UTextBlock* LevelText;
```
- `meta = (BindWidget)` → A widget with the same name must exist in the Blueprint designer
- The pointer is automatically bound in C++ → safe to use without `nullptr` checks (since BindWidget is mandatory)

**UpdateHP Implementation:**
```cpp
void URPGHUDWidget::UpdateHP(float Current, float Max)
{
    if (HPBar)
    {
        HPBar->SetPercent(Current / Max);
    }
}
```
- `SetPercent(float)`: Accepts a value between 0.0 and 1.0 (0% to 100%)
- Beware of division by zero when `Max` is 0 → add defensive code in production

**UpdateLevel / UpdateGold:**
```cpp
LevelText->SetText(FText::FromString(FString::Printf(TEXT("Lv. %d"), Level)));
```
- `FText::FromString()`: Converts FString → FText (UI uses FText)
- `FString::Printf()`: C-style format string
- For production with localization needs, use `NSLOCTEXT` or String Tables instead

---

## Checklist

- [ ] Can you explain the differences between Canvas Panel, Overlay, VerticalBox, and HorizontalBox?
- [ ] Can you set Anchors so that UI stays in the correct position when the resolution changes?
- [ ] Do you understand the meaning of Alignment values and what (0.5, 0.5) does?
- [ ] Can you create a C++ class that inherits from `UUserWidget`?
- [ ] Can you explain the role and constraints of `meta = (BindWidget)`?
- [ ] Can you create a widget with `CreateWidget<T>()` and display it with `AddToViewport()`?
- [ ] Can you update HP/stamina bars using `UProgressBar::SetPercent()`?
- [ ] Can you update level and gold text using `UTextBlock::SetText()`?
- [ ] Can you play a Widget Animation from C++ using `PlayAnimation()`?
- [ ] Do you know the difference between `BindWidget` and `BindWidgetOptional`?
