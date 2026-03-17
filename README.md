# UE5 RPG Game Dev Study

A step-by-step study repository for building an RPG game with Unreal Engine 5.
Organized around Markdown notes and C++ code examples — UE5 binaries and assets are managed locally only.

## Roadmap

### Phase 1 — Foundations

| # | Topic | Key Concepts | Status |
|---|-------|-------------|--------|
| 00 | [Setup](./00-setup/) | UE5 installation, project creation, editor settings | ⬜ |
| 01 | [Editor Basics](./01-editor-basics/) | Viewport, Content Browser, Level Editor | ⬜ |
| 02 | [Blueprint Fundamentals](./02-blueprint-fundamentals/) | Variables, Event Graph, Functions, Flow Control | ⬜ |
| 03 | [C++ Fundamentals](./03-cpp-fundamentals/) | UObject, AActor, UActorComponent, Macros | ⬜ |

### Phase 2 — Building a Character

| # | Topic | Key Concepts | Status |
|---|-------|-------------|--------|
| 04 | [Character & Movement](./04-character-movement/) | ACharacter, AnimBP, State Machine | ⬜ |
| 05 | [Enhanced Input](./05-enhanced-input/) | Input Action, Mapping Context, Triggers | ⬜ |
| 06 | [UI / UMG](./06-ui-umg/) | Widget Blueprint, HUD Binding, UMG | ⬜ |

### Phase 3 — Core RPG Systems

| # | Topic | Key Concepts | Status |
|---|-------|-------------|--------|
| 07 | [Combat System](./07-combat-system/) | GAS, Damage, Hit Detection | ⬜ |
| 08 | [Inventory & Items](./08-inventory-items/) | DataTable, Data Asset, TArray | ⬜ |
| 09 | [AI / NPC](./09-ai-npc/) | Behavior Tree, Blackboard, EQS | ⬜ |

### Phase 4 — Polish & Finishing Touches

| # | Topic | Key Concepts | Status |
|---|-------|-------------|--------|
| 10 | [Save / Load](./10-save-load/) | USaveGame, Serialization | ⬜ |
| 11 | [Level Design](./11-level-design/) | World Partition, Nanite, Lumen | ⬜ |
| 12 | [Polish](./12-polish/) | Niagara, MetaSound, Post-Process | ⬜ |

### Reference

| Document | Description |
|----------|-------------|
| [C++ Macros Cheatsheet](./cheatsheet/cpp-macros.md) | UPROPERTY, UFUNCTION, UCLASS, etc. |
| [Common Patterns](./cheatsheet/common-patterns.md) | Delegate, Timer, Async patterns |
| [Debug Tips](./cheatsheet/debug-tips.md) | Logging, DrawDebug, Profiling |

## Repo Strategy

- **This repo**: Markdown notes + C++ code examples only (lightweight)
- **UE5 project files**: Local only (excluded via `.gitignore`)
- Can split into a dedicated project repo with Git LFS later if needed

## Conventions

- **C++ Standard**: C++17 (UE5 default)
- **Naming**: Epic Games coding standard — `F` (struct), `U` (UObject), `A` (AActor), `E` (enum)
- **Comments**: English
