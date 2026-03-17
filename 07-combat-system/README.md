# 07. Combat System

## Learning Objectives

- Understand and utilize UE5's damage framework (`AActor::TakeDamage`, `FDamageEvent`)
- Identify the core components of the Gameplay Ability System (GAS) and perform basic setup
- Define an `AttributeSet` to manage character stats (Health, Mana, AttackPower, etc.)
- Create a `GameplayEffect` to apply instant damage
- Understand the differences between hit detection methods: Line Trace, Sphere Trace, and Collision Overlap
- Implement a combo attack system using Anim Montages and Notifies

---

## Key Concepts

### 1. UE5 Damage Framework

UE5 handles damage through the `AActor::TakeDamage()` function by default.

| Element | Description |
|---------|-------------|
| `UGameplayStatics::ApplyDamage()` | Simple damage delivery. Internally calls `TakeDamage()` |
| `UGameplayStatics::ApplyPointDamage()` | Includes hit location information |
| `UGameplayStatics::ApplyRadialDamage()` | Area damage (explosions, etc.) |
| `FDamageEvent` | Base struct for damage events |
| `FPointDamageEvent` | Point-specific damage event |
| `FRadialDamageEvent` | Radial damage event |

```cpp
// Basic damage application
UGameplayStatics::ApplyDamage(
    TargetActor,       // Target
    DamageAmount,      // Damage amount
    InstigatorController, // Controller that caused the damage
    DamageCauser,      // Actor that dealt the damage
    UDamageType::StaticClass() // Damage type
);
```

### 2. Gameplay Ability System (GAS) Overview

GAS is an ability-based combat system framework provided by UE5. It enables structured management of skills, buffs, debuffs, and more in large-scale RPGs.

| Component | Class | Role |
|-----------|-------|------|
| **AbilitySystemComponent** | `UAbilitySystemComponent` | Core GAS component. Attached to the character |
| **GameplayAbility** | `UGameplayAbility` | Defines individual abilities (skills) |
| **GameplayEffect** | `UGameplayEffect` | Stat modification effects (damage, healing, buffs) |
| **AttributeSet** | `UAttributeSet` | Collection of numeric attributes for a character |
| **GameplayTag** | `FGameplayTag` | Tag system for representing states/conditions |
| **GameplayCue** | `AGameplayCueNotify` | Visual/audio feedback (effects, sounds) |

#### GAS Setup Order

1. **Enable Plugin**: Add the `GameplayAbilities` plugin to `.uproject`
2. **Module Dependencies**: Add `"GameplayAbilities"`, `"GameplayTags"`, `"GameplayTasks"` to `Build.cs`
3. **Add AbilitySystemComponent**: Attach the component to the character class
4. **Create AttributeSet**: Define attributes like Health, Mana, etc.
5. **Create GameplayAbility**: Implement abilities such as attacks and skills
6. **Create GameplayEffect**: Define effects such as damage and buffs

```cpp
// Add to Build.cs
PublicDependencyModuleNames.AddRange(new string[] {
    "GameplayAbilities",
    "GameplayTags",
    "GameplayTasks"
});
```

### 3. AttributeSet

`UAttributeSet` is the class that manages a character's numeric attributes in GAS. Each attribute is declared using `FGameplayAttributeData`.

Example attributes:
- **Health / MaxHealth**: Hit points
- **Mana / MaxMana**: Mana (skill resource)
- **AttackPower**: Attack power
- **Defense**: Defense

The `ATTRIBUTE_ACCESSORS` macro automatically generates Getter/Setter/Init functions.

```cpp
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)
```

→ Example code: [examples/RPGAttributeSet.h](examples/RPGAttributeSet.h), [examples/RPGAttributeSet.cpp](examples/RPGAttributeSet.cpp)

### 4. Damage via GameplayEffect

`UGameplayEffect` is created in Blueprints. Setting the `Duration Policy` to **Instant** makes it an immediately applied damage effect.

| Duration Policy | Description |
|----------------|-------------|
| **Instant** | Applied immediately and then removed (damage, healing) |
| **Duration** | Persists for a set period of time (poison, burn) |
| **Infinite** | Persists until manually removed (passive buffs) |

Configuration example:
- Modifier → Attribute: `Health`
- Modifier Op: `Additive` (negative value for damage)
- Magnitude: `-20.0` (20 damage)

### 5. Hit Detection

| Method | Function | Characteristics |
|--------|----------|-----------------|
| **Line Trace** | `LineTraceSingleByChannel` | Straight ray. Bullets, lasers, etc. |
| **Sphere Trace** | `SweepSingleByChannel` | Sphere-shaped sweep. Suited for melee attacks |
| **Collision Overlap** | `OverlapMultiByChannel` | Detects multiple targets within an area. Area attacks |
| **Physics Overlap** | Collision component `OnOverlapBegin` | Event-based. Trigger volumes |

```cpp
// Sphere Trace example
FHitResult HitResult;
FCollisionShape SphereShape = FCollisionShape::MakeSphere(AttackRadius);
bool bHit = GetWorld()->SweepSingleByChannel(
    HitResult,
    Start,
    End,
    FQuat::Identity,
    ECC_Pawn,
    SphereShape
);
```

### 6. Combo Attack System

The key to the combo system is the combination of **Anim Montages** and **Notifies**.

**Implementation flow:**

```
[Input] → StartAttack()
   ↓
[Play Montage] → AttackMontage[ComboIndex]
   ↓
[Notify: ComboWindow opens] → HandleComboWindow()
   ↓
   ├── [Input received] → ComboCount++ → Next montage
   │
   └── [No input or last combo] → ResetCombo()
```

**Anim Notify types:**
- `AN_ComboWindow`: Marks the window where combo input is accepted
- `AN_EnableHit`: Starts hit detection
- `AN_DisableHit`: Ends hit detection
- `AN_ResetCombo`: Resets the combo

→ Example code: [examples/CombatComponent.h](examples/CombatComponent.h), [examples/CombatComponent.cpp](examples/CombatComponent.cpp)

---

## Practice Guide

### Practice 1: Basic Melee Attack Implementation

1. **Create CombatComponent**
   - Create `UCombatComponent` inheriting from `UActorComponent`
   - Declare `BaseDamage`, `AttackRange`, `AttackRadius` properties
   - Register combo montages via an `AttackMontage` array

2. **Set Up Animation Montages**
   - Create a 3-hit combo attack montage (left → right → heavy attack)
   - Place `AN_ComboWindow`, `AN_EnableHit`, `AN_DisableHit` notifies in each montage
   - Separate combo segments using montage sections

3. **Implement Hit Detection**
   - Perform a Sphere Trace in `PerformTrace()`
   - Sweep forward from the character (`GetActorForwardVector()`) for `AttackRange` distance
   - Call `ApplyDamage()` on hit

4. **Set Up Damage Reception**
   - Override `TakeDamage()` on the target character
   - Reduce Health → handle death when it drops to 0 or below

### Practice 2: GAS-Based Combat System

1. **Add AbilitySystemComponent**
   ```cpp
   // Add to Character header
   UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
   UAbilitySystemComponent* AbilitySystemComponent;
   ```

2. **Register RPGAttributeSet**
   - Register the AttributeSet with the ASC in `BeginPlay()`
   - Initialize Health, MaxHealth, Mana, MaxMana, AttackPower, Defense

3. **Create Damage GameplayEffect (Blueprint)**
   - Create `GE_MeleeDamage`
   - Duration: Instant
   - Modifier: Health, Additive, ScalableFloat(Magnitude = -20)

4. **Implement Attack via GameplayAbility**
   - Create `GA_MeleeAttack` Blueprint
   - Play montage → hit detection → apply GE

---

## C++ Code Walkthrough

### CombatComponent Structure

```
UCombatComponent
├── Properties
│   ├── BaseDamage (float): Base damage value
│   ├── AttackRange (float): Attack range
│   ├── AttackRadius (float): Attack detection radius
│   ├── bCanAttack (bool): Whether the character can attack
│   ├── AttackMontages (TArray<UAnimMontage*>): Array of combo montages
│   ├── ComboCount (int32): Current combo step
│   └── MaxCombo (int32): Maximum combo count
├── Functions
│   ├── StartAttack(): Begin attack (play montage)
│   ├── PerformTrace(): Sphere Trace hit detection
│   ├── HandleComboWindow(): Advance the combo
│   └── ResetCombo(): Reset the combo
└── Delegate
    └── FOnHitDetected: Broadcasts when a hit occurs
```

→ Full code: [examples/CombatComponent.h](examples/CombatComponent.h) / [examples/CombatComponent.cpp](examples/CombatComponent.cpp)

### RPGAttributeSet Structure

```
URPGAttributeSet
├── Attributes (FGameplayAttributeData)
│   ├── Health (100)
│   ├── MaxHealth (100)
│   ├── Mana (50)
│   ├── MaxMana (50)
│   ├── AttackPower (10)
│   └── Defense (5)
├── Overrides
│   ├── PostGameplayEffectExecute(): Clamps Health value
│   └── GetLifetimeReplicatedProps(): Replication setup
└── Macros
    └── ATTRIBUTE_ACCESSORS: Auto-generates Getter/Setter for each attribute
```

→ Full code: [examples/RPGAttributeSet.h](examples/RPGAttributeSet.h) / [examples/RPGAttributeSet.cpp](examples/RPGAttributeSet.cpp)

### Key Code Points

**1. Sphere Trace Hit Detection (`CombatComponent.cpp`)**

A sphere is projected forward from the character to detect enemies. `SweepSingleByChannel` returns a single hit, while `SweepMultiByChannel` returns multiple hits.

```cpp
FVector Start = OwnerCharacter->GetActorLocation();
FVector End = Start + OwnerCharacter->GetActorForwardVector() * AttackRange;
// Detect only pawns via the ECC_Pawn channel
GetWorld()->SweepSingleByChannel(HitResult, Start, End, FQuat::Identity, ECC_Pawn, Shape);
```

**2. PostGameplayEffectExecute (`RPGAttributeSet.cpp`)**

This callback is called immediately after a GameplayEffect is applied. It is used to clamp attribute values within valid ranges.

```cpp
if (Data.EvaluatedData.Attribute == GetHealthAttribute())
{
    SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
}
```

**3. Combo Processing Flow**

```cpp
StartAttack() → PlayMontage(AttackMontages[ComboCount])
  → [AnimNotify_ComboWindow] → HandleComboWindow() → ComboCount++
  → [AnimNotify_End or MaxCombo] → ResetCombo()
```

---

## Checklist

- [ ] Can you deliver basic damage using `UGameplayStatics::ApplyDamage()`?
- [ ] Can you override `TakeDamage()` to receive damage?
- [ ] Have you enabled the GAS plugin and added dependencies to `Build.cs`?
- [ ] Can you add an `AbilitySystemComponent` to a character?
- [ ] Can you create a custom `AttributeSet` by inheriting from `UAttributeSet`?
- [ ] Do you understand the purpose of the `ATTRIBUTE_ACCESSORS` macro?
- [ ] Can you implement attribute clamping in `PostGameplayEffectExecute()`?
- [ ] Can you create an Instant `GameplayEffect` to apply damage?
- [ ] Can you explain the difference between Line Trace and Sphere Trace?
- [ ] Can you implement melee attack hit detection using a Sphere Trace?
- [ ] Do you understand the flow of a combo system using Anim Montages and Notifies?
- [ ] Can you implement combo count management and reset logic in `CombatComponent`?
- [ ] Can you design damage calculation logic that accounts for attack power and defense?

---

## References

- [UE5 Official Docs - Gameplay Ability System](https://docs.unrealengine.com/5.0/en-US/gameplay-ability-system-for-unreal-engine/)
- [UE5 Official Docs - Damage](https://docs.unrealengine.com/5.0/en-US/API/Runtime/Engine/GameFramework/AActor/TakeDamage/)
- [UE5 Official Docs - Animation Montage](https://docs.unrealengine.com/5.0/en-US/animation-montage-in-unreal-engine/)
