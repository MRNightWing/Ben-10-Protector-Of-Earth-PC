# Ben 10: Protector of Earth — Native PC Engine Port

A native **C++20 / SDL2** engine reconstruction and PC port of *Ben 10: Protector of Earth* (Sony PSP, Europe `ULES00906`), built by reverse-engineering High Voltage Software's **Quantum Engine** (`EBOOT.ELF` MIPS binary, `BIGB` v163 archives, `.r4m` level geometry, and `.r4s` strat WAD files).

> **Note:** No copyrighted game assets (`.iso`, `game_files/`, extracted WADs) are included in this repository.

---

## Architecture Overview

| Subsystem | Source | Responsibility |
| :--- | :--- | :--- |
| **Core Engine** | `src/core/engine.cpp`, `include/core/engine.h` | Main game loop, level/entity lifecycle, camera & combat state |
| **PSP Hardware Abstraction Layer (HAL)** | `src/platform/psp_ctrl.cpp`, `psp_display.cpp`, `psp_kernel.cpp` | Maps `sceCtrl`, `sceDisplay`, and `sceKernel` calls to SDL2 & Windows/PC |
| **Software 3D Rasterizer & HUD** | `src/video/renderer.cpp`, `include/video/renderer.h` | `512x272` ABGR8888 framebuffer + float depth buffer, 3D triangle rasterizer, wireframe/solid toggle, HUD & minimap |
| **Quantum Engine Asset Pipeline** | `src/quantum/r4m_parser.cpp`, `r4s_parser.cpp`, `streamer.cpp` | Parses `.r4m` level geometry, `.r4s` strat WADs, and streams `BIGB` level data (`CStreamManager`) |
| **Gameplay Entities** | `src/entities/player.cpp`, `src/entities/enemy.cpp` | 6 playable Omnitrix forms (`Ben Tennyson`, `Four Arms`, `Heatblast`, `XLR8`, `Cannonbolt`, `Wildvine`) & Vilgax Drone AI |
| **Audio Synthesizer** | `src/audio/audio.cpp`, `include/audio/audio.h` | Procedural SDL2 audio SFX & background audio callback |

---

## Reverse Engineering Documentation

- [docs/function_map.md](docs/function_map.md): Verified MIPS function addresses and syscall cross-references from `EBOOT.ELF` (`Engine_MainLoop`, `CStreamManager`, `PSPFile`, `sceDisplay`, `sceCtrl`, `sceMpeg`).

---

## Build Instructions (Windows / MinGW64)

### Prerequisites
- **GCC / MinGW64** (`w64devkit` with `g++` supporting C++20)
- **SDL2** (`x86_64-w64-mingw32` development libraries)

### Build with Make (Release `-O3`)
```powershell
C:\tools\w64devkit\bin\mingw32-make.exe -j4
.\bin\ben10_pc.exe
```

### Build with CMake
```powershell
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

---

## Controls (PC & Gamepad Mapping)
- **Move:** `WASD` / Arrow Keys / Gamepad Left Stick
- **Jump (`X`):** `Space` / `Z`
- **Light Attack (`Square`):** `Left Mouse Button` / `J` / `X`
- **Heavy / Signature Skill (`Triangle`):** `Right Mouse Button` / `K`
  - *Heatblast:* Launches fireballs
  - *XLR8:* High-speed dash strike
  - *Cannonbolt:* Rolling slam impulse
- **Switch Omnitrix Form (`L` / `R`):** `Q` / `E`
- **Camera Orbit & Zoom:** Mouse Movement + Scroll Wheel (in 3D Orbit mode)
- **Toggle Camera Mode (`3D Orbit` / `2.5D Classic`):** `C`
- **Pause / Resume:** `P`
- **Restart Stage:** `R`
- **Toggle BGM Mute:** `M`
- **Toggle Wireframe / Solid Shading:** `V`
- **Start Game (Title Screen):** `Space` / `Enter` / `Left Mouse Button`
