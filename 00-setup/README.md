# 00 — UE5 Installation & Project Setup

## Learning Objectives

By the end of this chapter you will be able to:

- Install the Epic Games Launcher and download the UE5 engine.
- Create a C++ Third Person project.
- Understand the project folder structure (`Source/`, `Content/`, `Config/`, `Plugins/`).
- Open and build a UE5 project in Visual Studio 2022 or Rider.
- Configure basic editor settings (e.g., disabling auto-save).

---

## Key Concepts

| Term | Description |
|------|-------------|
| **Epic Games Launcher** | The official launcher for downloading and managing Unreal Engine |
| **UE 5.4+** | The recommended engine version for this study (stable Nanite / Lumen) |
| **Third Person Template** | A project template with pre-configured character movement and camera |
| **Source/** | The folder containing C++ source code |
| **Content/** | The folder storing assets (materials, meshes, Blueprints, etc.) |
| **Config/** | Project configuration files such as `DefaultEngine.ini` and `DefaultGame.ini` |
| **Plugins/** | Project-specific plugin folder |
| **.uproject** | Project metadata file (double-click to launch the editor) |
| **Build.cs** | Build configuration file defining module dependencies for a C++ module |
| **Target.cs** | Build target configuration for Editor / Game / Server, etc. |

---

## Practice Guide

### 1. Install the Epic Games Launcher

1. Go to [https://www.unrealengine.com/download](https://www.unrealengine.com/download).
2. Click **Download** to get the installer.
3. After installation, log in with your Epic Games account.

### 2. Download the UE5 Engine

1. In the Launcher, go to the **Unreal Engine** tab on the left → **Library**.
2. Click the **+** button to add a new engine version.
3. Select **5.4** or later from the dropdown and click **Install**.
4. It is recommended to set the install path to an SSD (at least 50 GB of free space).

> **Tip:** Under "Options," you can safely uncheck **Starter Content** and **Templates**. They can be added later when needed.

### 3. Create a C++ Third Person Project

1. In the Launcher, click the **Launch** button to start the engine.
2. Select the **Games** category → **Third Person** template.
3. Under **Project Defaults**:
   - Select **C++** (not Blueprint-only).
   - Choose whether to include **Starter Content**.
   - Enable **Raytracing** if your GPU supports it.
4. Set the project name and path, then click **Create**.

### 4. Verify the Project Folder Structure

Check that the following folders exist at the project root:

```
MyProject/
├── Config/                  # INI configuration files
│   ├── DefaultEditor.ini
│   ├── DefaultEngine.ini
│   └── DefaultGame.ini
├── Content/                 # Assets (uasset, umap)
├── Plugins/                 # Project-specific plugins
├── Source/
│   └── MyProject/
│       ├── MyProject.Build.cs
│       ├── MyProject.h
│       ├── MyProject.cpp
│       ├── MyProjectCharacter.h
│       └── MyProjectCharacter.cpp
├── MyProject.uproject
├── MyProject.sln            # Visual Studio solution
└── Binaries/                # Build output (excluded from Git)
```

### 5. IDE Setup

#### Visual Studio 2022

1. In UE5, go to **Edit → Editor Preferences → Source Code → Source Code Editor** and select `Visual Studio 2022`.
2. In Visual Studio, go to **Extensions → Manage Extensions** and install the `UnrealVS` extension.
3. Under `Tools → Options → IntelliSense`, enable **Disable Squiggles** to hide false errors caused by UE macros.

#### Rider

1. Install Rider via JetBrains Toolbox or the official website.
2. Open the `.uproject` file directly in Rider, or set `Rider` under **Editor Preferences → Source Code Editor**.
3. Rider has built-in Unreal Engine support, so no additional plugins are needed.

### 6. First Build & Run

1. In the UE5 editor, press **Ctrl+Shift+B** or use the menu **Build → Build Solution** to compile.
2. Check the **Output Log** at the bottom of the editor for `Build Succeeded`.
3. Click the **Play (▶)** button in the toolbar to test in PIE (Play In Editor) mode.

> **Note:** After modifying C++ code, closing the editor and building from the IDE is more stable than **Hot Reload**. Use **Live Coding (Ctrl+Alt+F11)** only for minor changes.

### 7. Recommended Editor Settings

| Setting | Path | Value |
|---------|------|-------|
| Disable auto-save | Edit → Editor Preferences → Loading & Saving → Auto Save | **Off** |
| Editor startup map | Edit → Project Settings → Maps & Modes → Editor Startup Map | Set to your preferred map |
| Show compiler warnings | Edit → Editor Preferences → General → Misc → Show Compiler Warnings | **On** |
| Source code editor | Edit → Editor Preferences → Source Code → Source Code Editor | VS2022 / Rider |

---

## Checklist

- [ ] Installed the Epic Games Launcher and logged in.
- [ ] Installed UE5 version 5.4 or later.
- [ ] Created a C++ Third Person project.
- [ ] Verified the `Source/`, `Content/`, and `Config/` folder structure.
- [ ] Opened the project in an IDE (Visual Studio 2022 or Rider).
- [ ] Completed the first build successfully.
- [ ] Ran the game in PIE mode and confirmed character movement.
- [ ] Disabled auto-save.
