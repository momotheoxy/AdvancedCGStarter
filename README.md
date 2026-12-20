# AdvancedCGStarter — Starter repo (Advanced Computer Graphics)

This repository is the shared starter for **05506083 Advanced Computer Graphics** (2/2569). Lab 1 is a refresher on indexed polygons and a check that your OpenGL development environment works.

## Lab 1 Topic: Back to Basics — Polygons (VAO/VBO/EBO)

You will implement and understand:
- VAO / VBO / EBO (indexed drawing)
- Minimal GLSL shader (vertex + fragment)
- Uniforms (`uMVP`, `uColor`)
- Drawing:
  - Triangle
  - Quad (two triangles)
  - Regular N-gon (triangle fan indices)

### Controls
- `1` : Triangle
- `2` : Quad
- `3` : N-gon (default N = 8)
- `UP/DOWN` : increase/decrease N (3..64) in N-gon mode
- `ESC` : Exit

---

## Build (vcpkg + CMake)

Install CMake, a C++17 compiler and vcpkg before configuring the project.
The included presets require **CMake 3.23 or newer**. If you use the Visual
Studio 2026 generator, install **CMake 4.2 or newer**.

The vcpkg manifest installs GLFW, GLEW and GLM during CMake configuration.
Make sure the `VCPKG_ROOT` environment variable points to your vcpkg folder.

### Build from a terminal (optional)

From the repository root, select the matching configure and build presets:

| Platform | Configure preset | Debug build preset |
|---|---|---|
| Windows / VS2022 | `win-msvc-2022` | `build-win-2022-debug` |
| Windows / VS2026 | `win-msvc-2026` | `build-win-2026-debug` |
| macOS Intel | `mac-intel` | `build-mac-intel` |
| macOS Apple Silicon | `mac-arm64` | `build-mac-arm64` |
| Linux x64 | `linux-x64` | `build-linux` |

For example, on Windows with VS2026:

```powershell
cmake --preset win-msvc-2026
cmake --build --preset build-win-2026-debug
cd build/Debug
.\AdvancedCGStarter.exe
```

On macOS/Linux, the executable is in `build/`, so run
`cd build` and then `./AdvancedCGStarter`.

Always launch from the repository root or the executable directory so
relative shader paths resolve correctly. The build copies the `Shaders/`
directory beside the executable on each build, even after shader-only edits.
Later lab projects can also include an `Assets/` directory; reconfigure
after adding it, then build to copy its contents.

---

## Quick Start

1) Install tools (see your OS below)  
2) Clone the repo and open it in **VS Code**  
3) **CMake: Select Configure Preset** → **CMake: Select Build Preset** → build (**F7**) → run (**F5**)

Repo: https://github.com/momotheoxy/AdvancedCGStarter

---

## VS Code Extensions (all OS)

- **C/C++** (by Microsoft)  
- **CMake Tools** (by Microsoft)

---

## Windows (MSVC) — Setup

1. Install **Visual Studio 2026 or Visual Studio 2022 (Community)** with **Desktop development with C++**
   https://visualstudio.microsoft.com/downloads/

2. Open **PowerShell** and install:
   ```powershell
   winget install Git.Git
   winget install Kitware.CMake
   ```

3. Install vcpkg:
   ```powershell
   git clone https://github.com/microsoft/vcpkg $env:USERPROFILE\vcpkg
   & $env:USERPROFILE\vcpkg\bootstrap-vcpkg.bat
   setx VCPKG_ROOT "$env:USERPROFILE\vcpkg"
   ```

4. Close and reopen VS Code and PowerShell after setting `VCPKG_ROOT`. Verify the toolchain file exists (should print True):
   ```powershell
   Test-Path "$env:USERPROFILE\vcpkg\scripts\buildsystems\vcpkg.cmake"
   ```

**We use MSVC on Windows (Visual Studio generator), not MinGW.**

---

## macOS (Intel & Apple Silicon) — Setup

1. Command Line Tools:
   ```bash
   xcode-select --install
   ```

2. Homebrew (if you don’t have it):
   ```bash
   /bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"
   ```

3. Tools:
   ```bash
   brew install git cmake ninja pkg-config
   ```

4. vcpkg:
   ```bash
   git clone https://github.com/microsoft/vcpkg ~/vcpkg
   ~/vcpkg/bootstrap-vcpkg.sh
   echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.bashrc   # or ~/.zshrc
   export VCPKG_ROOT="$HOME/vcpkg"
   ```

**macOS uses an OpenGL core, forward-compatible context (OpenGL 4.1 max).**

---

## Linux (Ubuntu/Debian) — Setup

   ```bash
   sudo apt update
   sudo apt install -y build-essential git cmake ninja-build pkg-config curl zip unzip tar xorg-dev libgl1-mesa-dev libglu1-mesa-dev
   git clone https://github.com/microsoft/vcpkg ~/vcpkg
   ~/vcpkg/bootstrap-vcpkg.sh
   echo 'export VCPKG_ROOT="$HOME/vcpkg"' >> ~/.bashrc
   export VCPKG_ROOT="$HOME/vcpkg"
   ```

---

## Get the Code

   ```bash
   git clone https://github.com/momotheoxy/AdvancedCGStarter
   cd AdvancedCGStarter
   ```

**Open the folder root in VS Code (the same folder that contains CMakeLists.txt).**

---

## Configure, Build, Run (VS Code)

1. **Select a Configure Preset**  
   Press **Ctrl/Cmd + Shift + P** → **CMake: Select Configure Preset**:
   - **Windows** → select *Windows MSVC (VS2026)* or *Windows MSVC (VS2022)* to match your installed compiler
   - **macOS (Intel)** → *macOS Intel (x64, Ninja)*
   - **macOS (Apple Silicon)** → *macOS Apple Silicon (arm64, Ninja)*
   - **Linux** → *Linux x64 (Ninja)*

2. **Select the matching Debug build preset** using **CMake: Select Build Preset**.

3. **Build**
   Press **F7** (or *Terminal → Run Build Task… → Build (CMake preset)*).  
   The first build will install `glew`, `glfw3`, `glm` via vcpkg.

4. **Run / Debug**
   Press **F5** (choose the matching debug config the first time).

---

## Important notes (Windows)

- **Open the correct folder**  
  Always open **the cloned repo folder** as your VS Code workspace (the folder that contains `CMakeLists.txt`).  
  VS Code will then use the `.vscode` files **from the repo**.  
  If you open a different folder, VS Code may create new `.vscode` files and **won’t use** the repo settings.

- **Avoid Unicode paths**  
  Do **not** put the project in a path with non-ASCII characters (e.g., Thai letters).  
  Use a simple path like: `C:\Dev\AdvancedCGStarter`.

- **Avoid OneDrive locks**  
  Building inside OneDrive can fail due to file locks. Prefer a local path, e.g., `C:\Dev\AdvancedCGStarter`.

---

## Troubleshooting (Windows)

- **“Could not find toolchain file … vcpkg.cmake”**  
  Make sure `VCPKG_ROOT` is set and the file exists at  
  `C:\Users\<you>\vcpkg\scripts\buildsystems\vcpkg.cmake`.  
  Then run **CMake: Delete Cache and Reconfigure**.

- **CMake picked GNU/MinGW instead of MSVC**  
  You used the wrong preset or an old cache.  
  Select the matching **Windows MSVC (VS2026/VS2022)** preset → **CMake: Delete Cache and Reconfigure**.
  The log should say: `The CXX compiler identification is MSVC …`.

- **Ninja not found (Windows)**  
  You are on a Ninja preset by mistake. Use the matching **Windows MSVC (VS2026/VS2022)** preset (MSBuild).
  Ninja is only used on macOS/Linux here.

- **glfw/glew config not accepted**  
  Don’t mix toolchains. On Windows use MSVC with the `x64-windows` triplet.  
  If you changed toolchains, delete `build/` and reconfigure.

---

## Folder Layout

```
AdvancedCGStarter/
├─ src/
│  ├─ main.cpp
│  └─ Libs/
│     ├─ Mesh.h
│     ├─ Mesh.cpp
│     ├─ Shader.h
│     ├─ Shader.cpp
│     ├─ Window.h
│     └─ Window.cpp
│     ├─ stb_image.h
│     └─ stb_image.cpp
├─ Shaders/
│  └─ Lab1/
│     ├─ basic.vert
│     └─ basic.frag
├─ .vscode/
│  ├─ settings.json
│  ├─ launch.json
│  └─ tasks.json
├─ CMakeLists.txt
├─ CMakePresets.json
├─ vcpkg.json
└─ README.md
```

---

## File Map
- `src/main.cpp` : Lab 1 program
- `src/Libs/Window.*` : GLFW + GLEW init and viewport setup
- `src/Libs/Shader.*` : shader compile + uniforms
- `Shaders/Lab1/*` : Lab 1 shaders

---

## Lab 1 checks
1. Students can build + run and see a triangle.
2. They can switch to quad and verify indices.
3. They can generate an N-gon and explain triangle fan indexing.
4. Resize the window: polygons should retain their proportions.
5. Edit the fragment shader, build again and check that its changes are visible.

If a shader is missing or fails to compile, the program prints the file
name and compiler/linker diagnostics instead of silently drawing a blank
window.

---

## License / Credits

- Uses **GLEW**, **GLFW**, **GLM** via **vcpkg**  
- Uses stb_image
- For educational use in advanced computer graphics labs
