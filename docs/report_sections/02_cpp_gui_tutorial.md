## 5. Game Development in C++ Tutorial

Building a graphical desktop game in C++ is a substantial step up from writing console-based coursework programs. Beyond core algorithms and data structures, a graphical application must manage a cross-platform windowing system, process real-time mouse and keyboard events, render layered 2D geometry at a stable frame rate, play synchronized audio, and link external binary libraries reliably across compilers.

This section provides a complete, step-by-step engineering tutorial on setting up, architecting, writing, compiling, and debugging a C++ GUI game project using **CMake** and **SFML 3.1.0** — the exact technology stack powering **NoGoNoLife**. Every toolchain command, CMake directive, and API call in this guide is aligned with modern **C++17/C++20** and the **SFML 3.x** specification rather than legacy SFML 2.x conventions. By the end of this tutorial, a developer starting from a clean Windows workstation will be able to build and run a self-contained interactive 9x9 Go board prototype and understand how to scale it into a full-featured Go application.

---

### 5.1 Development Environment Setup

A reliable C++ GUI development workflow requires four foundational components: a standards-compliant C++17 (or newer) compiler, the CMake build-system generator, Git for source control and library vendoring, and an editor or IDE configured for CMake diagnostics. On Windows 10 and Windows 11 (64-bit), **NoGoNoLife** targets **Visual Studio 2026 (MSVC)** as its primary toolchain while maintaining compatibility with **MinGW-w64 (GCC)**.

#### 5.1.1 System Prerequisites

Before installing tools, ensure the development machine meets the following baseline requirements:

- **Operating System**: Windows 10 or Windows 11 (64-bit, x86_64).
- **Graphics Driver**: Any integrated or discrete GPU supporting OpenGL 3.3+ (SFML's `Graphics` module renders hardware-accelerated 2D primitives through OpenGL).
- **Disk Space**: At least 4–6 GB free for the MSVC C++ build tools, CMake, and the vendored SFML source tree plus build artifacts.
- **Audio Output**: A standard Windows WASAPI-compatible audio device (optional for headless builds, required at runtime for `SFML::Audio` playback).

#### 5.1.2 Step 1: Installing a Modern C++17/C++20 Compiler

Because **SFML 3.1.0** mandates **C++17** at minimum (making heavy use of `std::optional`, `std::variant`, `std::filesystem`, and `std::string_view`), an up-to-date compiler toolchain is required. Choose one of the two supported Windows toolchains below.

**Option A: Microsoft Visual Studio 2026 / MSVC (Primary Project Toolchain)**

1. Download and launch the **Visual Studio Installer** (Visual Studio 2026 Community Edition, major version `18`).
2. Under the **Workloads** tab, select **Desktop development with C++**.
3. In the **Installation details** pane on the right, confirm that the following components are checked:
   - *MSVC C++ x64/x86 build tools (latest)*
   - *Windows 11 SDK* (or Windows 10 SDK)
   - *C++ CMake tools for Windows*
4. Complete the installation. Whenever compiling from a standard Windows Command Prompt (`cmd.exe`), initialize the 64-bit MSVC compiler environment variables using `vcvars64.bat`:

```bat
"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
```

> **Note for PowerShell Users:** Running `vcvars64.bat` directly inside PowerShell spawns a temporary `cmd` subshell whose environment variables do not persist after exit. Either launch the **x64 Native Tools Command Prompt for VS** from the Start Menu, or use the Visual Studio CMake generator (`cmake -B build`), which automatically locates the installed MSVC toolset without requiring manual `vcvars64.bat` invocation.

**Option B: MinGW-w64 / GCC (Lightweight Alternative)**

If a smaller footprint than Visual Studio is desired, install **MinGW-w64 (UCRT64)** via [MSYS2](https://www.msys2.org/) or a standalone **WinLibs** archive (GCC 13.2+ or 14+ with POSIX threads and UCRT runtime):

1. Install MSYS2 and open the **MSYS2 UCRT64** terminal.
2. Install the GCC compiler, `mingw32-make`, Ninja, and CMake:

```sh
pacman -Syu
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-ninja
```

3. Add `C:\msys64\ucrt64\bin` to your Windows `PATH` environment variable so `g++` and `mingw32-make` are accessible from any terminal.

> **Important ABI Rule:** Never mix libraries compiled with MSVC (`.lib` / `.dll`) and object files compiled with MinGW-w64 (`.a` / `.dll`), or even across incompatible MinGW exception models (SEH vs. Dwarf-2). Compiling SFML directly from source alongside your project via CMake completely eliminates ABI mismatch errors.

#### 5.1.3 Step 2: Installing CMake and Git

1. **CMake**: Download the Windows x64 installer from [cmake.org](https://cmake.org/download/) and select *"Add CMake to the system PATH for all users"* during setup.
   - **Version Requirement Note**: While `NoGoNoLife`'s root `CMakeLists.txt` declares `cmake_minimum_required(VERSION 3.23)`, the vendored `vendored/SFML/CMakeLists.txt` for **SFML 3.1.0** requires **CMake 3.28 or newer**. Installing **CMake 3.28+** (or 3.30+/4.x) ensures both the root project and the vendored SFML subproject configure cleanly without version errors.
2. **Git**: Install [Git for Windows](https://git-scm.com/download/win) with default options so `git` is available in Command Prompt and PowerShell.

#### 5.1.4 Step 3: Configuring the IDE (VS Code or Visual Studio)

- **Visual Studio Code (Recommended Lightweight IDE)**:
  1. Install the **C/C++** extension (`ms-vscode.cpptools`) for IntelliSense, code navigation, and debugging.
  2. Install the **CMake Tools** extension (`ms-vscode.cmake-tools`) to select compiler kits (Visual Studio 2026 amd64 or GCC UCRT64), configure `CMakeLists.txt` automatically, and launch targets with one click.
  3. Open the project root folder (`File -> Open Folder...`), press `Ctrl+Shift+P`, run **CMake: Select a Kit**, and pick your installed MSVC or MinGW-w64 toolchain.
- **Visual Studio 2026 IDE**:
  1. Select **Open a local folder** and choose the repository root containing `CMakeLists.txt`.
  2. Visual Studio parses `CMakeLists.txt` natively, populates the target dropdown (`NoGoNoLife.exe` or `GoStarter.exe`), and enables F5 visual debugging with breakpoints and memory inspection.

#### 5.1.5 Step 4: Vendoring SFML 3.1.0

Rather than requiring every team member to manually install prebuilt binaries and configure global `CMAKE_PREFIX_PATH` variables, `NoGoNoLife` **vendors** SFML 3.1.0 inside a local `vendored/SFML` directory and compiles it automatically as part of the CMake build. From the project root, clone SFML into `vendored/SFML` and pin it to the `3.1.0` release tag:

```sh
mkdir vendored
cd vendored
git clone --branch 3.1.0 --depth 1 https://github.com/SFML/SFML.git
cd ..
```

Vendoring provides three concrete engineering advantages for team coursework:
1. **Reproducible Builds**: Every teammate builds against the exact same SFML 3.1.0 commit.
2. **Zero ABI Friction**: CMake compiles SFML with the exact same compiler, C++ standard, and Debug/Release runtime library (`/MDd` vs. `/MD`) as the game executable.
3. **Self-Contained Submodules**: SFML 3.1.0 bundles its own low-level dependencies (FreeType for fonts, miniaudio for audio playback, stb_image for textures, and OpenGL headers), so no extra system libraries need to be installed on Windows.

#### 5.1.6 Verifying the Environment

Open a terminal (or the x64 Native Tools Command Prompt for MSVC) and confirm every required tool responds properly:

```sh
cmake --version      # Expected: cmake version 3.28.0 or higher
git --version        # Expected: git version 2.40+
cl                   # (MSVC) Expected: Microsoft (R) C/C++ Optimizing Compiler
g++ --version        # (MinGW) Expected: g++ (Rev..., Built by MSYS2...) 13.x / 14.x
```

If all checks succeed and `vendored/SFML/CMakeLists.txt` is present, the development environment is ready.

---

### 5.2 Overview of Useful C++ Game & GUI Libraries

C++ deliberately omits standard graphics, windowing, and audio APIs from its standard library (`std`). Consequently, every C++ graphical game relies on an external framework. Choosing the right library depends on whether the project is a custom-rendered 2D game, a traditional form-based desktop utility, or a hardware-intensive 3D engine.

#### 5.2.1 Library Comparison Matrix

The table below compares five widely adopted C++ game and GUI libraries evaluated during the design of `NoGoNoLife`:

| Library | Category | API Paradigm | Built-in Modules | Learning Curve | License | Best Fit |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **SFML 3.1.0** | 2D Multimedia / Game Framework | Modern Object-Oriented C++17 (`sf::RenderWindow`, `sf::Shape`, `sf::Text`, `sf::Sound`) | System, Window, Graphics (2D + Shaders), Audio, Network | **Low–Moderate** | zlib/png (permissive) | 2D board games, indie games, educational GUI projects |
| **SDL2 / SDL3** | Low-Level Multimedia Abstraction | C-style procedural API (`SDL_Window*`, `SDL_Renderer*`, manual resource cleanup) | Windowing, 2D Renderer, Input, Audio; separate add-ons (`SDL_image`, `SDL_ttf`, `SDL_mixer`) | **Moderate** | zlib (permissive) | Cross-platform commercial engines, console ports, custom Vulkan/OpenGL apps |
| **Qt 6** | Full Desktop Application Framework | Object-Oriented C++ + Meta-Object Compiler (MOC), Signals/Slots, QML | Rich native widgets, layouts, SQL, networking, multimedia, 2D/3D views | **High** | LGPLv3 / Commercial | Complex desktop productivity apps, enterprise GUIs, form-heavy editors |
| **Raylib 5** | Beginner-Friendly Game Library | Procedural C99 API (`InitWindow`, `DrawCircle`, `BeginDrawing`) with C++ compatibility | 2D & 3D Shapes, Textures, Fonts, Audio, Math, basic GUI (`raygui`) | **Very Low** | zlib/libpng (permissive) | Rapid prototyping, small 2D/3D arcade games, introductory workshops |
| **Dear ImGui** | Immediate-Mode GUI Library | Immediate-mode C++ (`ImGui::Button("Undo")`) layered over a host renderer (SFML/SDL/OpenGL) | Buttons, sliders, tables, popups, docking, plots (no windowing or audio of its own) | **Low** (for UI) + Backend Setup | MIT (permissive) | Game editors, debug overlays, settings panels, tool UIs |

#### 5.2.2 Detailed Evaluation of Each Library

1. **SFML (Simple and Fast Multimedia Library — Version 3.1.0)**:
   SFML offers a clean, idiomatic C++17 abstraction split into five cohesive modules: `System` (vectors, clocks, UTF strings), `Window` (OS windows, OpenGL contexts, type-safe events), `Graphics` (hardware-accelerated 2D shapes, sprites, textures, TrueType fonts, render targets), `Audio` (buffered `sf::Sound` effects and streamed `sf::Music` tracks), and `Network`. Because SFML ships image loading, font rendering, and audio decoding out of the box, developers do not have to hunt down and link four separate companion libraries.

2. **SDL2 / SDL3 (Simple DirectMedia Layer)**:
   SDL is the industry workhorse behind Valve's Steam client and thousands of commercial games. Its C API provides unmatched platform coverage (including consoles and mobile devices) and fine-grained hardware control. However, its C-style pointer management requires developers to write RAII wrappers (`std::unique_ptr` with custom deleters) to avoid memory leaks, and essential capabilities such as PNG decoding (`SDL_image`), TrueType fonts (`SDL_ttf`), and MP3/WAV mixing (`SDL_mixer`) must be fetched and configured as separate libraries.

3. **Qt 6**:
   Qt is the gold standard for conventional desktop GUI software (menus, file dialogs, tree views, accessibility). For a Go board game, however, Qt introduces significant build complexity: it requires a multi-gigabyte SDK installation, relies on a custom preprocessor (`moc`) for signals and slots, and enforces a strict event/widget architecture that makes custom animated game loops and pixel-level canvas rendering more verbose than necessary for an introductory CS160 project.

4. **Raylib 5**:
   Raylib excels at minimal setup and rapid prototyping, offering single-function drawing calls and built-in 3D helpers. Its primary trade-off in a C++ software-engineering course is its global-state procedural C design (e.g., implicit active window and global audio context), which teaches fewer C++ RAII, encapsulation, and type-safety habits than SFML 3's object-oriented design.

5. **Dear ImGui**:
   Dear ImGui is not a standalone multimedia framework—it cannot open an OS window, decode PNG files, or play audio by itself. Instead, it plugs into a backend such as SFML (`imgui-sfml`) or SDL to draw crisp developer panels and menus in immediate mode. It is an outstanding companion for debugging tools or settings dialogs, though rendering custom game boards and textured Go stones still requires an underlying 2D graphics library.

#### 5.2.3 Why SFML 3.1.0 Was Selected for `NoGoNoLife`

For a 2D strategy board game like Go, **SFML 3.1.0** hits the optimal balance between simplicity, performance, and modern C++ design:

- **Direct Geometric Mapping**: A Go board consists of layered 2D primitives — a wooden surface (`sf::RectangleShape`), orthogonal grid lines, star points (`sf::CircleShape`), textured black/white stones (`sf::Texture` applied to `sf::CircleShape`), translucent hover previews, and crisp sidebar typography (`sf::Text`). SFML maps every one of these concepts to a clean C++ class.
- **All-in-One Multimedia**: `NoGoNoLife` plays stone-placement and UI sound effects (`sf::SoundBuffer` + `sf::Sound`) alongside looping MP3 background music (`sf::Music`) and loads PNG textures and TrueType fonts (`zpix.ttf`) using a single vendored dependency (`vendored/SFML`).
- **Compile-Time Safety in SFML 3**: SFML 3.1.0 modernized its entire API to C++17, replacing error-prone raw event unions with `std::variant`/`std::optional`, deleting rvalue constructors on `sf::Text` and `sf::Sound` to prevent dangling pointers, and enforcing strongly typed vectors (`sf::Vector2u`, `sf::Vector2f`, `sf::Vector2i`).
- **Low Barrier to Onboarding**: New contributors can read `ui/game_window.cpp` and understand the full window lifecycle, event loop, and rendering pipeline in under an hour without fighting heavyweight IDE code generators.

---

### 5.3 Structuring a C++ GUI Game Project with CMake

Small C++ console programs can be compiled with a single command such as `g++ main.cpp -o app`. Once a project introduces multiple `.cpp`/`.hpp` modules, a third-party graphics library, and runtime assets (fonts, images, audio files), manual compiler invocations become fragile and unmaintainable. **CMake** solves this by describing targets, dependencies, include paths, and asset copy rules declaratively in a platform-independent `CMakeLists.txt`.

#### 5.3.1 Recommended Folder Hierarchy

A clean GUI game repository separates **framework-independent game logic** from **UI/rendering code**, **runtime assets**, and **vendored dependencies**:

```text
GoStarter/
├── CMakeLists.txt              # Top-level CMake build definition
├── include/
│   └── BoardModel.hpp          # Pure C++ game state & rules (no SFML headers)
├── src/
│   ├── BoardModel.cpp          # Game logic implementation
│   └── main.cpp                # SFML 3.1.0 window, event loop & renderer
├── assets/
│   ├── fonts/
│   │   └── zpix.ttf            # TrueType UI font (copied next to executable)
│   └── audio/
│       └── sfx/
│           └── stone_0.wav     # Optional stone placement sound effect
├── vendored/
│   └── SFML/                   # Vendored SFML 3.1.0 source tree
└── build/                      # Out-of-source build directory (git-ignored)
```

Notice how directly this starter layout scales into the full **NoGoNoLife** repository structure:

| Starter Directory | Equivalent in `NoGoNoLife` | Responsibility |
| :--- | :--- | :--- |
| `include/` & `src/BoardModel.*` | `engine/` (`engine.*`, `handler.*`, `MCTSRandomAI.*`, `MinimaxAI.*`) | Pure C++ board representation, rules, history, and AI |
| `src/main.cpp` | `controller/` (`main.*`, `systemutil.*`) & `ui/` (`game_window.*`, `assets.*`) | Entry point, SFML window, custom widgets, textures, and audio |
| `assets/` | `assets/` (`fonts/`, `textures/`, `audio/music/`, `audio/sfx/`) | Runtime media copied into the executable output directory |
| `vendored/SFML/` | `vendored/SFML/` | Vendored SFML 3.1.0 library built from source |
| *(optional logging)* | `debug/` (`log.hpp`, `log.cpp`) | Lightweight diagnostic logging macros |

#### 5.3.2 Complete Annotated `CMakeLists.txt`

Place the following `CMakeLists.txt` in the root of the starter project. It mirrors `NoGoNoLife`'s actual build architecture while adding explicit C++17 enforcement and an optional DLL copy step for dynamic builds:

```cmake
# SFML 3.1.0 requires CMake 3.28+ when built as a subdirectory.
cmake_minimum_required(VERSION 3.28)

project(GoStarter VERSION 1.0.0 LANGUAGES CXX)

# Enforce C++17 (minimum required by SFML 3.1.0) without compiler-specific extensions.
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Place executables and shared libraries in a predictable per-configuration directory
# (e.g., build/Debug/ or build/Release/) so SFML DLLs sit alongside the executable.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")

# Configure vendored SFML modules before calling add_subdirectory():
# enable Audio for stone SFX, and disable Network to speed up compilation.
set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)

# Add vendored SFML 3.1.0. EXCLUDE_FROM_ALL ensures CMake only compiles the
# SFML targets actually linked by GoStarter (skipping SFML's own examples/tests).
add_subdirectory(vendored/SFML EXCLUDE_FROM_ALL)

# 1. Pure game-logic library (zero SFML dependency -> fast to compile and easy to unit-test).
add_library(GoCore STATIC
    include/BoardModel.hpp
    src/BoardModel.cpp
)
target_include_directories(GoCore
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 2. SFML GUI executable target.
add_executable(GoStarter
    src/main.cpp
)

# Link our core logic library and the four SFML 3 modules used by the GUI.
target_link_libraries(GoStarter
    PRIVATE
        GoCore
        SFML::Graphics
        SFML::Window
        SFML::System
        SFML::Audio
)

# 3. Custom build target that mirrors the assets/ folder into the executable directory.
add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/assets"
        "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIGURATION>/assets"
    COMMENT "Copying runtime assets to build output directory..."
)
add_dependencies(GoStarter copy_assets)

# 4. On Windows shared builds, ensure any runtime DLLs (e.g. sfml-*-3.dll) are
#    copied next to GoStarter.exe automatically after linking.
if(WIN32)
    add_custom_command(TARGET GoStarter POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:GoStarter>
            $<TARGET_FILE_DIR:GoStarter>
        COMMAND_EXPAND_LISTS
    )
endif()
```

#### 5.3.3 Key CMake Concepts Explained

- **Out-of-Source Builds (`-B build`)**: SFML 3.1.0 explicitly rejects in-source builds (`In-source builds are not permitted!`). Keeping all generated Makefiles, Visual Studio `.sln` files, and `.obj` files inside `build/` guarantees that deleting `build/` completely resets the build state without touching source code.
- **Target-Based Linking (`target_link_libraries`)**: Linking `SFML::Graphics` automatically propagates SFML's public header include directories, preprocessor defines (such as `SFML_STATIC` when built statically), and transitive dependencies (like OpenGL and FreeType). Avoid legacy global `include_directories()` or `link_libraries()` calls.
- **Generator Expressions (`$<CONFIGURATION>` and `$<TARGET_RUNTIME_DLLS:...>`)**: Multi-configuration generators like Visual Studio generate a single build tree capable of compiling both `Debug` and `Release` binaries. Generator expressions are evaluated at build time rather than configure time, ensuring `assets/` and DLLs are copied into `build/Debug/` for Debug builds and `build/Release/` for Release builds.
- **Dependency Ordering (`add_dependencies(GoStarter copy_assets)`)**: Declaring `copy_assets` as a dependency of `GoStarter` ensures that every build refreshes `assets/` in the output folder before execution, mirroring lines 18–20 and 54 of `NoGoNoLife`'s own `CMakeLists.txt`.

---

### 5.4 Complete Starter Project Code (Minimal Interactive SFML 3.1.0 Go Board)

This starter project implements a complete, compilable, interactive **9x9 Go board** using **C++17** and **SFML 3.1.0**. It demonstrates every foundational GUI game mechanic used in `NoGoNoLife`:

1. Opening an anti-aliased `sf::RenderWindow` with a 60 FPS frame cap.
2. Loading a TrueType font (`sf::Font::openFromFile`) and an optional stone-placement sound effect (`sf::SoundBuffer` + `std::optional<sf::Sound>`).
3. Running the canonical event-update-render game loop (`pollEvent` -> update -> `clear` -> `draw` -> `display`).
4. Drawing a wooden 9x9 Go board, grid lines, 5 star points (*hoshi*), placed black/white stones (`sf::CircleShape`), a translucent hover preview stone, and a sidebar status HUD (`sf::Text`).
5. Converting pixel mouse coordinates `(x, y)` into board intersections `(row, col)` with a snap-tolerance radius.
6. Supporting **Undo** (`U` key), **Reset** (`R` key), and clean exit (`Esc` key or window close button).

#### 5.4.1 Game Logic Header (`include/BoardModel.hpp`)

```cpp
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

// Represents the occupancy state of a single board intersection.
enum class Cell : std::uint8_t {
    Empty = 0,
    Black = 1,
    White = 2
};

// Stores a single placed move to support undo history and turn tracking.
struct MoveRecord {
    int  row;
    int  col;
    Cell stone;
};

// Pure C++ 9x9 Go board model (intentionally has ZERO SFML dependencies).
class BoardModel {
public:
    static constexpr int kSize = 9;

    BoardModel();

    // Clears the board, resets turn to Black, and empties move history.
    void reset();

    // Returns true if (row, col) lies within [0, kSize - 1].
    bool isInside(int row, int col) const;

    // Returns the cell state at (row, col), or Cell::Empty if out of bounds.
    Cell getCell(int row, int col) const;

    // Places the current player's stone if (row, col) is valid and empty.
    // Returns true on success and switches the active turn.
    bool tryPlaceStone(int row, int col);

    // Reverts the most recently placed stone and restores the previous turn.
    bool undoLastMove();

    bool isBlackTurn() const { return blackTurn_; }
    std::size_t moveCount() const { return history_.size(); }
    const std::vector<MoveRecord>& history() const { return history_; }

private:
    std::array<std::array<Cell, kSize>, kSize> grid_{};
    bool blackTurn_ = true;
    std::vector<MoveRecord> history_;
};
```

#### 5.4.2 Game Logic Implementation (`src/BoardModel.cpp`)

```cpp
#include "BoardModel.hpp"

BoardModel::BoardModel() {
    reset();
}

void BoardModel::reset() {
    for (auto& row : grid_) {
        row.fill(Cell::Empty);
    }
    blackTurn_ = true;
    history_.clear();
}

bool BoardModel::isInside(int row, int col) const {
    return row >= 0 && row < kSize && col >= 0 && col < kSize;
}

Cell BoardModel::getCell(int row, int col) const {
    if (!isInside(row, col)) {
        return Cell::Empty;
    }
    return grid_[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
}

bool BoardModel::tryPlaceStone(int row, int col) {
    if (!isInside(row, col)) {
        return false;
    }

    auto& target = grid_[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
    if (target != Cell::Empty) {
        return false; // Intersection already occupied.
    }

    const Cell placed = blackTurn_ ? Cell::Black : Cell::White;
    target = placed;
    history_.push_back(MoveRecord{row, col, placed});
    blackTurn_ = !blackTurn_;
    return true;
}

bool BoardModel::undoLastMove() {
    if (history_.empty()) {
        return false;
    }

    const MoveRecord last = history_.back();
    history_.pop_back();
    grid_[static_cast<std::size_t>(last.row)][static_cast<std::size_t>(last.col)] = Cell::Empty;
    blackTurn_ = (last.stone == Cell::Black);
    return true;
}
```

#### 5.4.3 SFML 3.1.0 GUI Application (`src/main.cpp`)

```cpp
#include "BoardModel.hpp"

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <array>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <utility>

namespace {

// --- Window & Board Layout Constants ---
constexpr unsigned int kWindowWidth  = 1020;
constexpr unsigned int kWindowHeight = 760;

constexpr float kBoardMargin  = 60.f;  // Distance from window edge to outer grid line
constexpr float kBoardApron   = 40.f;  // Wooden border outside the outer grid lines
constexpr float kBoardSpan    = static_cast<float>(kWindowHeight) - 2.f * kBoardMargin; // 640 px
constexpr float kGridSpacing  = kBoardSpan / static_cast<float>(BoardModel::kSize - 1); // 80 px
constexpr float kStoneRadius  = kGridSpacing * 0.43f;  // 34.4 px
constexpr float kSnapRadius   = kGridSpacing * 0.38f;  // 30.4 px click/hover tolerance

constexpr float kSidebarX      = 760.f;
constexpr float kSidebarY      = 20.f;
constexpr float kSidebarWidth  = 240.f;
constexpr float kSidebarHeight = 720.f;

// Standard 9x9 star points (hoshi) in 0-indexed (row, col) coordinates.
constexpr std::array<std::pair<int, int>, 5> kHoshiPoints = {{
    {2, 2}, {2, 6}, {4, 4}, {6, 2}, {6, 6}
}};

// Converts a 0-indexed (row, col) board intersection to window pixel coordinates.
sf::Vector2f boardToPixel(int row, int col) {
    return {
        kBoardMargin + static_cast<float>(col) * kGridSpacing,
        kBoardMargin + static_cast<float>(row) * kGridSpacing
    };
}

// Maps a window pixel coordinate to the nearest board intersection if within kSnapRadius.
bool pixelToBoard(sf::Vector2i pixel, int& outRow, int& outCol) {
    const float fx = static_cast<float>(pixel.x);
    const float fy = static_cast<float>(pixel.y);

    const int col = static_cast<int>(std::lround((fx - kBoardMargin) / kGridSpacing));
    const int row = static_cast<int>(std::lround((fy - kBoardMargin) / kGridSpacing));

    if (row < 0 || row >= BoardModel::kSize || col < 0 || col >= BoardModel::kSize) {
        return false;
    }

    const sf::Vector2f center = boardToPixel(row, col);
    const float dx = fx - center.x;
    const float dy = fy - center.y;
    if ((dx * dx + dy * dy) > (kSnapRadius * kSnapRadius)) {
        return false; // Cursor is too far from the intersection center.
    }

    outRow = row;
    outCol = col;
    return true;
}

// Draws either a solid placed stone or a translucent hover preview ("ghost") stone.
void drawStone(sf::RenderWindow& window, int row, int col, Cell color, bool isGhost) {
    const sf::Vector2f center = boardToPixel(row, col);

    if (!isGhost) {
        // Subtle drop shadow under placed stones for depth.
        sf::CircleShape shadow(kStoneRadius);
        shadow.setOrigin({kStoneRadius, kStoneRadius});
        shadow.setPosition({center.x + 3.f, center.y + 4.f});
        shadow.setFillColor(sf::Color(0, 0, 0, 65));
        window.draw(shadow);
    }

    sf::CircleShape stone(kStoneRadius);
    stone.setOrigin({kStoneRadius, kStoneRadius});
    stone.setPosition(center);

    const std::uint8_t alpha = isGhost ? 110 : 255;
    if (color == Cell::Black) {
        stone.setFillColor(sf::Color(28, 28, 32, alpha));
        stone.setOutlineColor(sf::Color(70, 70, 78, alpha));
    } else {
        stone.setFillColor(sf::Color(245, 245, 242, alpha));
        stone.setOutlineColor(sf::Color(150, 145, 138, alpha));
    }
    stone.setOutlineThickness(isGhost ? 1.f : 1.5f);

    window.draw(stone);
}

// Draws the wooden Go board, grid lines, star points, placed stones, and hover preview.
void renderBoard(
    sf::RenderWindow& window,
    const BoardModel& board,
    std::optional<std::pair<int, int>> hoverCell
) {
    // 1. Wooden board surface with a crisp border.
    const float boardOuterSize = kBoardSpan + 2.f * kBoardApron;
    sf::RectangleShape wood({boardOuterSize, boardOuterSize});
    wood.setPosition({kBoardMargin - kBoardApron, kBoardMargin - kBoardApron});
    wood.setFillColor(sf::Color(220, 179, 92));
    wood.setOutlineColor(sf::Color(135, 96, 42));
    wood.setOutlineThickness(3.f);
    window.draw(wood);

    // 2. Orthogonal 9x9 grid lines.
    const sf::Color lineColor(48, 34, 18);
    for (int i = 0; i < BoardModel::kSize; ++i) {
        const float offset = kBoardMargin + static_cast<float>(i) * kGridSpacing;
        const float thickness = (i == 0 || i == BoardModel::kSize - 1) ? 2.5f : 1.5f;

        sf::RectangleShape horizontal({kBoardSpan, thickness});
        horizontal.setOrigin({0.f, thickness * 0.5f});
        horizontal.setPosition({kBoardMargin, offset});
        horizontal.setFillColor(lineColor);
        window.draw(horizontal);

        sf::RectangleShape vertical({thickness, kBoardSpan});
        vertical.setOrigin({thickness * 0.5f, 0.f});
        vertical.setPosition({offset, kBoardMargin});
        vertical.setFillColor(lineColor);
        window.draw(vertical);
    }

    // 3. Star points (hoshi).
    constexpr float kHoshiRadius = 5.5f;
    for (const auto& [row, col] : kHoshiPoints) {
        sf::CircleShape dot(kHoshiRadius);
        dot.setOrigin({kHoshiRadius, kHoshiRadius});
        dot.setPosition(boardToPixel(row, col));
        dot.setFillColor(lineColor);
        window.draw(dot);
    }

    // 4. Placed stones.
    for (int row = 0; row < BoardModel::kSize; ++row) {
        for (int col = 0; col < BoardModel::kSize; ++col) {
            const Cell cell = board.getCell(row, col);
            if (cell != Cell::Empty) {
                drawStone(window, row, col, cell, false);
            }
        }
    }

    // 5. Highlight marker on the most recently placed stone.
    if (!board.history().empty()) {
        const MoveRecord& last = board.history().back();
        constexpr float kMarkerRadius = 8.f;
        sf::CircleShape marker(kMarkerRadius);
        marker.setOrigin({kMarkerRadius, kMarkerRadius});
        marker.setPosition(boardToPixel(last.row, last.col));
        marker.setFillColor(sf::Color::Transparent);
        marker.setOutlineThickness(2.5f);
        marker.setOutlineColor(last.stone == Cell::Black ? sf::Color(240, 240, 240)
                                                         : sf::Color(35, 35, 35));
        window.draw(marker);
    }

    // 6. Hover ghost preview stone (only on unoccupied intersections).
    if (hoverCell.has_value()) {
        const auto [hr, hc] = *hoverCell;
        if (board.getCell(hr, hc) == Cell::Empty) {
            const Cell nextColor = board.isBlackTurn() ? Cell::Black : Cell::White;
            drawStone(window, hr, hc, nextColor, true);
        }
    }
}

// Draws the right-hand HUD sidebar with turn badge, move counter, and shortcuts.
void renderSidebar(
    sf::RenderWindow& window,
    const BoardModel& board,
    const sf::Font* uiFont,
    const std::string& statusMessage
) {
    sf::RectangleShape panel({kSidebarWidth, kSidebarHeight});
    panel.setPosition({kSidebarX, kSidebarY});
    panel.setFillColor(sf::Color(44, 48, 56));
    panel.setOutlineColor(sf::Color(80, 86, 98));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    // Visual turn indicator badge (renders even if the font file is unavailable).
    sf::CircleShape badge(22.f);
    badge.setOrigin({22.f, 22.f});
    badge.setPosition({kSidebarX + 44.f, kSidebarY + 110.f});
    badge.setFillColor(board.isBlackTurn() ? sf::Color(24, 24, 28) : sf::Color(245, 245, 242));
    badge.setOutlineColor(sf::Color(170, 170, 175));
    badge.setOutlineThickness(2.f);
    window.draw(badge);

    if (uiFont == nullptr) {
        return; // Skip text rendering gracefully if font failed to load.
    }

    // Title centered horizontally in the sidebar using SFML 3's Rect::size member.
    sf::Text title(*uiFont, "GO STARTER (9x9)", 20);
    title.setFillColor(sf::Color(240, 210, 130));
    const sf::FloatRect titleBounds = title.getLocalBounds();
    title.setPosition({
        kSidebarX + (kSidebarWidth - titleBounds.size.x) * 0.5f - titleBounds.position.x,
        kSidebarY + 26.f
    });
    window.draw(title);

    // Active turn label.
    sf::Text turnLabel(*uiFont, board.isBlackTurn() ? "Black's Turn" : "White's Turn", 18);
    turnLabel.setFillColor(sf::Color::White);
    turnLabel.setPosition({kSidebarX + 80.f, kSidebarY + 98.f});
    window.draw(turnLabel);

    // Move count readout.
    sf::Text moveLabel(*uiFont, "Moves: " + std::to_string(board.moveCount()), 17);
    moveLabel.setFillColor(sf::Color(210, 215, 224));
    moveLabel.setPosition({kSidebarX + 24.f, kSidebarY + 170.f});
    window.draw(moveLabel);

    // Dynamic status message (e.g., last coordinate or reset notification).
    sf::Text statusLabel(*uiFont, statusMessage, 15);
    statusLabel.setFillColor(sf::Color(160, 220, 180));
    statusLabel.setPosition({kSidebarX + 24.f, kSidebarY + 215.f});
    window.draw(statusLabel);

    // Controls reference block.
    sf::Text controls(
        *uiFont,
        "Controls:\n\n"
        "[Left Click]\n  Place Stone\n\n"
        "[U] Undo Move\n"
        "[R] Reset Board\n"
        "[Esc] Quit",
        15
    );
    controls.setFillColor(sf::Color(185, 192, 205));
    controls.setPosition({kSidebarX + 24.f, kSidebarY + 320.f});
    window.draw(controls);
}

} // namespace

int main() {
    // 1. Create an anti-aliased SFML 3.1.0 window.
    sf::ContextSettings contextSettings;
    contextSettings.antiAliasingLevel = 8;

    sf::RenderWindow window(
        sf::VideoMode({kWindowWidth, kWindowHeight}),
        "GoStarter - SFML 3.1.0 Tutorial",
        sf::Style::Titlebar | sf::Style::Close,
        sf::State::Windowed,
        contextSettings
    );
    window.setFramerateLimit(60);

    // 2. Load runtime font (keep sf::Font alive for the entire program lifetime).
    sf::Font uiFont;
    const bool fontLoaded = uiFont.openFromFile("assets/fonts/zpix.ttf");
    if (!fontLoaded) {
        std::cerr << "[Warning] Could not open assets/fonts/zpix.ttf; HUD text disabled.\n";
    }

    // 3. Load optional stone placement SFX.
    //    In SFML 3, sf::Sound has no default constructor, so std::optional<sf::Sound>
    //    lets us construct it only if the SoundBuffer loads successfully.
    sf::SoundBuffer stoneBuffer;
    std::optional<sf::Sound> stoneSound;
    if (stoneBuffer.loadFromFile("assets/audio/sfx/stone_0.wav")) {
        stoneSound.emplace(stoneBuffer);
        stoneSound->setVolume(75.f);
    } else {
        std::cerr << "[Warning] Could not load assets/audio/sfx/stone_0.wav; audio muted.\n";
    }

    // 4. Initialize model and transient UI state.
    BoardModel board;
    std::optional<std::pair<int, int>> hoverCell;
    std::string statusMessage = "Click an intersection";

    // 5. Canonical SFML 3 Game Loop: Poll Events -> Update -> Clear -> Draw -> Display.
    while (window.isOpen()) {
        // --- Phase A: Event Processing ---
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    window.close();
                } else if (key->code == sf::Keyboard::Key::R) {
                    board.reset();
                    statusMessage = "Board reset";
                } else if (key->code == sf::Keyboard::Key::U) {
                    if (board.undoLastMove()) {
                        statusMessage = "Undid last move";
                    } else {
                        statusMessage = "Nothing to undo";
                    }
                }
            } else if (const auto* moved = event->getIf<sf::Event::MouseMoved>()) {
                int row = 0;
                int col = 0;
                if (pixelToBoard(moved->position, row, col)) {
                    hoverCell = std::make_pair(row, col);
                } else {
                    hoverCell.reset();
                }
            } else if (const auto* pressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (pressed->button == sf::Mouse::Button::Left) {
                    int row = 0;
                    int col = 0;
                    if (pixelToBoard(pressed->position, row, col)) {
                        if (board.tryPlaceStone(row, col)) {
                            statusMessage = "Placed at (" + std::to_string(row + 1) +
                                            ", " + std::to_string(col + 1) + ")";
                            if (stoneSound.has_value()) {
                                stoneSound->play();
                            }
                        } else {
                            statusMessage = "Intersection occupied";
                        }
                    }
                }
            }
        }

        // --- Phase B: Render Frame (Painter's Algorithm) ---
        window.clear(sf::Color(30, 33, 39));
        renderBoard(window, board, hoverCell);
        renderSidebar(window, board, fontLoaded ? &uiFont : nullptr, statusMessage);
        window.display();
    }

    return 0;
}
```

---

### 5.5 Detailed Line-by-Line Code Explanation

To apply SFML 3.1.0 confidently in a larger codebase like `NoGoNoLife`, it is essential to understand *why* each subsystem in the starter code is written the way it is. The architecture follows a strict one-way dependency between the UI layer and the model layer, driven by the canonical game loop shown below:

```mermaid
flowchart TD
    Init["Startup: Create sf::RenderWindow, Load sf::Font & sf::SoundBuffer, Init BoardModel"] --> LoopCheck{"window.isOpen()?"}
    LoopCheck -- "No" --> Exit["Destroy Resources & Exit main()"]
    LoopCheck -- "Yes" --> Poll["Drain Event Queue: while (window.pollEvent())"]
    Poll --> EventSwitch{"Event Subtype"}
    EventSwitch -- "Closed / Key Esc" --> CloseWin["window.close()"]
    EventSwitch -- "Key R / Key U" --> MutateModel["board.reset() / board.undoLastMove()"]
    EventSwitch -- "MouseMoved" --> HoverMap["pixelToBoard() -> Update hoverCell"]
    EventSwitch -- "MouseButtonPressed (Left)" --> PlaceMove["pixelToBoard() -> board.tryPlaceStone() -> stoneSound.play()"]
    CloseWin --> RenderClear
    MutateModel --> RenderClear
    HoverMap --> RenderClear
    PlaceMove --> RenderClear
    RenderClear["Render Pass: window.clear()"] --> DrawBoard["renderBoard() (Wood -> Grid -> Hoshi -> Stones -> Marker -> Ghost)"]
    DrawBoard --> DrawHUD["renderSidebar() (Panel -> Turn Badge -> sf::Text HUD)"]
    DrawHUD --> Display["window.display() (Swap Buffers & Cap at 60 FPS)"]
    Display --> LoopCheck
```

#### 5.5.1 SFML 3.1.0 Breaking Changes vs. SFML 2.x

Many online tutorials, textbooks, and forum posts still target SFML 2.5/2.6. Copying SFML 2 code verbatim into an SFML 3.1.0 project produces immediate compiler errors. The table below summarizes every major SFML 3.1.0 change demonstrated in the starter code and in `NoGoNoLife`:

| Feature | Legacy SFML 2.x Syntax | Modern SFML 3.1.0 Syntax | Why SFML 3 Changed It |
| :--- | :--- | :--- | :--- |
| **Window VideoMode** | `sf::VideoMode(1020, 760)` | `sf::VideoMode({1020, 760})` | Unifies dimensions around strongly typed `sf::Vector2u`. |
| **Event Polling** | `sf::Event e; while (win.pollEvent(e))` | `while (const std::optional e = win.pollEvent())` | Eliminates uninitialized event objects outside the loop. |
| **Event Dispatch** | `if (e.type == sf::Event::Closed)` | `if (e->is<sf::Event::Closed>())` | Backed by `std::variant`; prevents accessing the wrong union field. |
| **Mouse Coordinates** | `e.mouseButton.x`, `e.mouseButton.y` | `pressed->position.x`, `pressed->position.y` | Type-safe `sf::Vector2i` via `event->getIf<sf::Event::MouseButtonPressed>()`. |
| **Enum Scoping** | `sf::Keyboard::Escape`, `sf::Mouse::Left` | `sf::Keyboard::Key::Escape`, `sf::Mouse::Button::Left` | Uses `enum class` to prevent implicit integer conversions and name collisions. |
| **Font Loading** | `font.loadFromFile("...")` | `font.openFromFile("...")` | Accurately reflects that FreeType streams glyph data from the open file on demand. |
| **Text Construction** | `sf::Text t; t.setFont(font);` | `sf::Text t(font, "Label", 20);` | Enforces valid invariants at construction; deletes `Text(const Font&&)` to block dangling temps. |
| **Sound Construction** | `sf::Sound s; s.setBuffer(buf);` | `sf::Sound s(buf);` | Guarantees a sound always references a live `sf::SoundBuffer`; no unattached state. |
| **Music Looping** | `music.setLoop(true);` | `music.setLooping(true);` | Consistent naming with `isLooping()`. |
| **Rectangle Bounds** | `bounds.left`, `bounds.width` | `bounds.position.x`, `bounds.size.x` | Represents rectangles as two `sf::Vector2<T>` members (`position` and `size`). |
| **Transform Setters** | `shape.setPosition(x, y);` | `shape.setPosition({x, y});` | Single vector overload reduces API bloat and aligns with `getPosition()`. |
| **Context Settings** | `settings.antialiasingLevel = 8;` | `settings.antiAliasingLevel = 8;` | Consistent camelCase naming (`antiAliasingLevel`). |

#### 5.5.2 Window Initialization, Anti-Aliasing, and Frame Pacing

In `main()`, window creation configures five explicit parameters:

```cpp
sf::ContextSettings contextSettings;
contextSettings.antiAliasingLevel = 8;

sf::RenderWindow window(
    sf::VideoMode({kWindowWidth, kWindowHeight}),
    "GoStarter - SFML 3.1.0 Tutorial",
    sf::Style::Titlebar | sf::Style::Close,
    sf::State::Windowed,
    contextSettings
);
window.setFramerateLimit(60);
```

- **Anti-Aliasing (`antiAliasingLevel = 8`)**: Go stones are circular (`sf::CircleShape`). Without multisample anti-aliasing (MSAA), circular outlines exhibit jagged "staircase" edges on standard displays. Setting `antiAliasingLevel = 8` instructs the OpenGL driver to smooth curved polygon edges automatically. Note that in `NoGoNoLife`'s `ui/game_window.cpp`, `sf::ContextSettings{0, 8}` configures `depthBits = 0` and `stencilBits = 8` to support UI masking; initializing named fields explicitly as shown above avoids accidentally transposing field order.
- **Window Style (`sf::Style::Titlebar | sf::Style::Close`)**: Omitting `sf::Style::Resize` locks the window to `1020x760`, which guarantees our fixed pixel layout constants remain aligned without requiring a dynamic `sf::View` letterbox recalculation.
- **Frame Pacing (`setFramerateLimit(60)`)**: Without a frame cap or V-Sync (`setVerticalSyncEnabled(true)`), the `while (window.isOpen())` loop executes tens of thousands of iterations per second, pegging a CPU core at 100% and wasting laptop battery. Capping at 60 FPS keeps input latency below ~16.7 ms while keeping CPU utilization near 1–2%.
- **Double Buffering (`clear` -> `draw` -> `display`)**: Every frame starts by clearing the hidden *back buffer* with a solid background color (`window.clear(...)`), draws every visible primitive onto that back buffer, and finally swaps the back buffer onto the monitor atomically via `window.display()`. Skipping `window.clear()` leaves trails of old frames behind moving objects such as the hover ghost stone.

#### 5.5.3 Event-Driven Input Handling (`std::optional` & `std::variant`)

Operating systems deliver user actions (clicks, cursor movement, key presses, window close requests) into an asynchronous event queue. Inside each frame, our game loop drains **all** pending events using a `while` loop:

```cpp
while (const std::optional event = window.pollEvent()) {
    if (event->is<sf::Event::Closed>()) { ... }
    else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) { ... }
    ...
}
```

Two subtleties are crucial here:
1. **Why `while`, not `if`?** During a single 16.7 ms frame, a fast mouse sweep can generate 5–10 `MouseMoved` events plus a `MouseButtonPressed` event. Using `if` instead of `while` would process only one event per frame, causing severe input lag and an unresponsive window.
2. **Type-Safe Inspection (`is<T>()` and `getIf<T>()`)**: Because `sf::Event` wraps a `std::variant` of strongly typed event structs, `event->getIf<sf::Event::KeyPressed>()` returns a valid pointer `const sf::Event::KeyPressed*` *only* when the active event truly is a key press, and `nullptr` otherwise. Attempting to read `key->code` on a mouse event is impossible at compile time. In `NoGoNoLife`'s `ui/game_window.cpp`, the exact same pattern dispatches `Closed`, `TextEntered`, `MouseMoved`, `MouseWheelScrolled`, `MouseButtonPressed`, and `MouseButtonReleased` events into dedicated handler methods.

#### 5.5.4 Coordinate Mapping Mathematics (Pixel Space <-> Board Grid Space)

The single most important mathematical component in any board game UI is bidirectional coordinate conversion between **logical grid space** `(row, col)` and **window pixel space** `(px, py)`.

**Forward Mapping (`boardToPixel`)**:
For an $N \times N$ Go board (here $N = 9$, with indices $0 \le \text{row}, \text{col} \le N - 1$) drawn inside a square span of $S = \text{kBoardSpan} = 640\text{ px}$ offset by margin $M = \text{kBoardMargin} = 60\text{ px}$, the distance between adjacent grid lines is:

$$\text{spacing} = \frac{S}{N - 1} = \frac{640}{8} = 80.0\text{ px}$$

Notice the denominator is $N - 1$ (the number of *gaps* between lines), **not** $N$. On a 9x9 Go board there are 9 intersections per axis separated by 8 intervals. Thus, intersection $(\text{row}, \text{col})$ lies at:

$$p_x = M + \text{col} \cdot \text{spacing}, \qquad p_y = M + \text{row} \cdot \text{spacing}$$

**Inverse Mapping (`pixelToBoard`)**:
Given a raw mouse click at pixel $(x, y)$, we invert the forward formula and round to the nearest integer intersection using `std::lround`:

$$\text{col} = \operatorname{round}\!\left(\frac{x - M}{\text{spacing}}\right), \qquad \text{row} = \operatorname{round}\!\left(\frac{y - M}{\text{spacing}}\right)$$

However, rounding alone is **not sufficient**: a click in the exact middle of four grid lines (equidistant from four intersections) would still round to some intersection, causing frustrating misclicks. To prevent accidental placements, `pixelToBoard` performs two guards:
1. **Bounds Guard**: Rejects any rounded `(row, col)` outside `[0, kSize - 1]`.
2. **Radial Snap Tolerance Guard**: Computes the Euclidean distance from the click `(x, y)` to the candidate intersection center `(cx, cy)` and checks:

$$(x - c_x)^2 + (y - c_y)^2 \le R_{\text{snap}}^2, \qquad R_{\text{snap}} = 0.38 \cdot \text{spacing} = 30.4\text{ px}$$

Using squared distances avoids an unnecessary `std::sqrt` call on every mouse-move event.

**Concrete Numerical Trace**:
Suppose the user clicks pixel `(308, 212)`:
- $\text{col} = \operatorname{round}((308 - 60) / 80) = \operatorname{round}(3.10) = 3$
- $\text{row} = \operatorname{round}((212 - 60) / 80) = \operatorname{round}(1.90) = 2$
- Candidate center: $c_x = 60 + 3 \times 80 = 300$, $c_y = 60 + 2 \times 80 = 220$.
- Squared distance: $(308 - 300)^2 + (212 - 220)^2 = 64 + 64 = 128 \le 30.4^2 = 924.16$.
- Result: Valid click on intersection `(row = 2, col = 3)`.

Now suppose the user clicks the midpoint `(260, 260)` between intersections `(2, 2)`, `(2, 3)`, `(3, 2)`, and `(3, 3)`:
- Nearest candidate center is `(220, 220)` or `(300, 300)`, giving $dx^2 + dy^2 = 40^2 + 40^2 = 3200 > 924.16$.
- Result: Rejected (`false`), preventing an unintended move.

*(In `NoGoNoLife`'s `ui/game_window.cpp`, `pixelToBoardPosition` uses the same `std::lround` approach with a square Chebyshev tolerance of `spacing * 0.35f` and outputs 1-based engine coordinates `boardX = column + 1`, `boardY = row + 1`.)*

#### 5.5.5 Rendering Order (Painter's Algorithm) and Origin Centering

In 2D graphics without a hardware depth buffer, objects drawn later paint directly over objects drawn earlier — a technique called the **Painter's Algorithm**. Our `renderBoard()` function strictly obeys this back-to-front ordering:

1. **Window Background (`window.clear`)** — dark neutral slate `#1E2127` so the warm wooden board stands out.
2. **Wooden Board Apron (`wood`)** — covers `[20, 740] x [20, 740]`.
3. **Grid Lines (`horizontal` & `vertical`)** — drawn on top of the wood; outer border lines are thickened (`2.5 px` vs. `1.5 px`) like a real Go *goban*.
4. **Star Points (*hoshi*)** — drawn directly over grid intersections at `(2,2)`, `(2,6)`, `(4,4)`, `(6,2)`, and `(6,6)`.
5. **Drop Shadows & Placed Stones** — drawn on top of the grid lines so intersections disappear cleanly underneath stones.
6. **Last-Move Marker** — a contrasting hollow ring drawn over the most recently played stone so both players immediately spot the latest move.
7. **Hover Ghost Stone** — drawn last on unoccupied intersections with `alpha = 110` (43% opacity), giving instant visual confirmation of which intersection will receive the click.

Notice how `setOrigin({kStoneRadius, kStoneRadius})` is called on every `sf::CircleShape` before `setPosition(center)`. By default, SFML positions all shapes by their **top-left bounding corner**. Shifting the local origin to the circle's center ensures that `stone.setPosition(boardToPixel(row, col))` places the stone's geometric center *directly* on the grid intersection rather than down-and-right by one radius.

Similarly, centering the sidebar title text uses SFML 3's `getLocalBounds()`:

```cpp
const sf::FloatRect titleBounds = title.getLocalBounds();
title.setPosition({
    kSidebarX + (kSidebarWidth - titleBounds.size.x) * 0.5f - titleBounds.position.x,
    kSidebarY + 26.f
});
```

Subtracting `titleBounds.position.x` compensates for small left-side glyph bearings that FreeType includes in `sf::Text` bounding boxes, achieving pixel-accurate centering.

#### 5.5.6 Resource Lifetime Management (`sf::Font`, `sf::Texture`, `sf::SoundBuffer`)

A classic C++ graphics bug is the **dangling resource pointer** (often called the *"White Square Problem"* in SFML). Heavy resources — `sf::Texture`, `sf::Font`, and `sf::SoundBuffer` — own GPU memory or decoded audio sample arrays. Lightweight drawable/playable handles — `sf::Sprite`, `sf::Text`, and `sf::Sound` — do **not** copy that heavy data; they store a non-owning pointer to it.

If a `sf::Font` or `sf::SoundBuffer` is declared as a local variable inside a helper function and destroyed when that function returns, any `sf::Text` or `sf::Sound` still pointing to it will exhibit undefined behavior (blank boxes, garbled glyphs, silence, or crashes).

SFML 3.1.0 mitigates this at compile time in two ways:
1. `sf::Text` and `sf::Sound` have **no default constructor** — you must pass an existing `sf::Font&` or `sf::SoundBuffer&` upon creation.
2. Their rvalue overloads are explicitly deleted (`Text(const Font&&) = delete;`, `Sound(const SoundBuffer&&) = delete;`), preventing code like `sf::Sound(sf::SoundBuffer("stone.wav"))` from compiling.

In our starter code:
- `uiFont` and `stoneBuffer` are declared at the top of `main()`, so they outlive the entire game loop and every `sf::Text` or `sf::Sound` that references them.
- Because audio is optional (the game should still run cleanly even if `stone_0.wav` is missing), we wrap `sf::Sound` in `std::optional<sf::Sound>` and call `stoneSound.emplace(stoneBuffer)` only after `stoneBuffer.loadFromFile(...)` succeeds.
- In `NoGoNoLife`, the same lifetime guarantee is achieved by storing all fonts, textures, sound buffers, and sounds in dedicated namespace-scoped globals inside `ui/assets.hpp` and `ui/assets.cpp` (e.g., `texture::Stone::black`, `audio::SFX::stoneBuffer`, `audio::SFX::stone`).

#### 5.5.7 Separating Game Logic from UI Rendering

Observe that `include/BoardModel.hpp` and `src/BoardModel.cpp` contain **zero** `#include <SFML/...>` directives. Keeping the game model decoupled from the rendering library provides four major engineering benefits:

1. **Automated Headless Testing**: You can compile `GoCore` into a standalone console test harness (without opening a window or loading OpenGL) and execute hundreds of automated rule assertions in milliseconds.
2. **High-Speed AI Simulation**: Algorithms like Monte Carlo Tree Search (`MCTSRandomAI`) and Minimax (`MinimaxAI`) clone and mutate board states thousands of times per second. Stripping all graphics state from the board struct keeps playouts fast and memory-compact.
3. **Independent UI Reskinning**: Swapping flat `sf::CircleShape` fills for marble or glitter stone textures (`stone.setTexture(&texture::Stone::black)` as in `NoGoNoLife`) requires editing only `drawStone()` in the UI layer — zero game-rule files change.
4. **Faster Incremental Compiles**: Modifying UI colors or sidebar layout recompiles only `main.cpp`, not the entire engine library.

---

### 5.6 Step-by-Step Compilation, Execution, and Common Pitfalls

With the project files (`CMakeLists.txt`, `include/BoardModel.hpp`, `src/BoardModel.cpp`, `src/main.cpp`), vendored SFML (`vendored/SFML/`), and assets (`assets/fonts/zpix.ttf`, `assets/audio/sfx/stone_0.wav`) in place, follow the workflow matching your chosen compiler.

#### 5.6.1 Compiling and Running with Visual Studio 2026 / MSVC

Visual Studio uses a **multi-configuration** CMake generator, meaning a single `cmake -B build` step generates solution files for both `Debug` and `Release` builds.

1. **Initialize the MSVC environment** (if using a plain Command Prompt):
   ```bat
   "C:\Program Files\Microsoft Visual Studio\18\Community\VC\Auxiliary\Build\vcvars64.bat"
   ```
2. **Configure the project** (creates the out-of-source `build/` folder and configures vendored SFML 3.1.0):
   ```sh
   cmake -B build
   ```
3. **Compile the project** (first build compiles SFML from source and takes ~1–3 minutes; subsequent builds take ~2 seconds):
   ```sh
   # Debug build (with symbols for breakpoints):
   cmake --build build --config Debug --parallel

   # Or optimized Release build (recommended for playtesting & AI performance):
   cmake --build build --config Release --parallel
   ```
4. **Run the executable from its output directory** so relative paths like `"assets/fonts/zpix.ttf"` resolve properly:
   ```sh
   cd build\Debug
   .\GoStarter.exe
   ```
   *(For the full `NoGoNoLife` project, the exact same commands produce `build\Debug\NoGoNoLife.exe` or `build\Release\NoGoNoLife.exe`.)*

#### 5.6.2 Compiling and Running with MinGW-w64 (GCC)

MinGW uses a **single-configuration** generator (`"MinGW Makefiles"` or `"Ninja"`), so the build type (`Debug` or `Release`) is specified at configure time via `-DCMAKE_BUILD_TYPE`.

1. **Configure with MinGW Makefiles**:
   ```sh
   cmake -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
   ```
2. **Compile in parallel**:
   ```sh
   cmake --build build --parallel
   ```
3. **Run the executable**:
   ```sh
   cd build\Release
   .\GoStarter.exe
   ```

> **Tip on Single-Config Output Paths:** When `-DCMAKE_BUILD_TYPE=Release` is supplied, `$<CONFIGURATION>` evaluates to `Release`, placing both `GoStarter.exe` and `assets/` inside `build/Release/`. If you omit `-DCMAKE_BUILD_TYPE` with MinGW Makefiles, `$<CONFIGURATION>` evaluates to an empty string and the binary lands directly in `build/GoStarter.exe`. Always pass `-DCMAKE_BUILD_TYPE=Debug` or `-DCMAKE_BUILD_TYPE=Release` explicitly on MinGW for predictable paths.

#### 5.6.3 Troubleshooting Common Build and Runtime Pitfalls

| Symptom / Error Message | Root Cause | Solution |
| :--- | :--- | :--- |
| **`0xc0000135` exit code** or *"The code execution cannot proceed because `sfml-graphics-d-3.dll` was not found"* | SFML was built as shared DLLs, but the `.dll` files are not in the same folder as the `.exe` or on `PATH`. | Ensure `CMAKE_RUNTIME_OUTPUT_DIRECTORY` is set before `add_subdirectory(vendored/SFML)` and keep the `POST_BUILD` `$<TARGET_RUNTIME_DLLS:...>` copy command in `CMakeLists.txt` (or build SFML statically with `-DBUILD_SHARED_LIBS=OFF`). |
| **`[Warning] Could not open assets/fonts/zpix.ttf`** and missing HUD text | The executable was launched from the repository root (`.\build\Debug\GoStarter.exe`) when `assets/` was copied into `build/Debug/assets`, or `copy_assets` did not run. | Always `cd` into the directory containing the `.exe` before launching (or set `"cwd": "${fileDirname}"` / Working Directory in VS Code `launch.json` or Visual Studio Debug Properties). |
| **`error: no matching constructor for initialization of 'sf::VideoMode'`** or **`'loadFromFile' is not a member of 'sf::Font'`** | Mixing legacy SFML 2.x tutorial code with SFML 3.1.0 headers. | Update to SFML 3.1.0 syntax: `sf::VideoMode({w, h})`, `font.openFromFile(...)`, `sf::Text(font, ...)`, `sf::Sound(buffer)`, and `std::optional` event polling (see Section 5.5.1). |
| **`CMake Error: CMake 3.28 or higher is required`** | An older system CMake (e.g., 3.23–3.27) cannot configure vendored SFML 3.1.0. | Upgrade CMake to **3.28+** (check `cmake --version` and ensure the newer CMake appears first in `PATH`). |
| **`In-source builds are not permitted!`** | Running `cmake .` directly inside the repository root. | Delete any stray `CMakeCache.txt` and `CMakeFiles/` from the root directory, then run `cmake -B build` instead. |
| **Stones or sprites render as solid white squares** | The `sf::Texture` object went out of scope or was moved in a reallocating `std::vector` while an `sf::Sprite`/`sf::Shape` still pointed to it. | Store `sf::Texture` instances in a long-lived asset manager (`assets.hpp`/`assets.cpp`) or `std::unordered_map` whose lifetime exceeds all draw calls. |
| **No sound plays even though `.wav` exists** | Either `SFML_BUILD_AUDIO` was left `OFF`, the `sf::SoundBuffer` was destroyed too early, or the audio file format is unsupported (e.g., corrupted codec). | Confirm `set(SFML_BUILD_AUDIO ON CACHE BOOL "" FORCE)`, keep `sf::SoundBuffer` alive alongside `sf::Sound`, and use standard PCM `.wav` (for SFX) or `.ogg`/`.mp3` (for `sf::Music`). |
| **Mouse clicks miss intersections slightly** | Confusing 0-indexed vs. 1-indexed board coordinates or dividing `kBoardSpan` by `kSize` instead of `kSize - 1`. | Verify `spacing = kBoardSpan / (kSize - 1)` and confirm whether the engine expects 0-based `[0..N-1]` or 1-based `[1..N]` indices (in `NoGoNoLife`, the engine uses 1-based `[1..19]`). |

#### 5.6.4 Extending the Starter into a Full Go Game (`NoGoNoLife`)

Once the 9x9 starter compiles and responds smoothly to clicks and keyboard commands, evolving it into a complete Go application like **NoGoNoLife** follows a clean, incremental roadmap:

1. **Scale the Board & Rule Engine**: Expand `kSize` from `9` to `19` (with 9 standard *hoshi* points at 4-4, 4-10, 4-16, etc.) and implement group/liberty tracking to execute multi-stone captures and enforce both the **Suicide** and **Ko** rules. While a simple prototype can start with iterative BFS/DFS flood-fill per move, **NoGoNoLife** (`engine/engine.hpp` and `engine/engine.cpp`) achieves high-speed incremental updates using a **Disjoint Set Union (DSU)** paired with bitset liberty sets (`go::Set2i`), reserving iterative stack-based DFS for territory evaluation in `roughScoring` (detailed in Section 4.4).
2. **Add Full State History**: Upgrade `MoveRecord` into per-move delta records storing placed and captured stone lists (like `Move::placed` and `Move::removed` in `NoGoNoLife`'s `previous_moves` / `future_moves` stacks) to support full **Undo** and **Redo**, consecutive **Pass** tracking, and end-game territory scoring.
3. **Build Reusable UI Widgets**: Encapsulate hit-testing (`sf::FloatRect::contains`) and hover/pressed/released state into reusable classes (`Button`, `Slider`, `DropdownSelector`, `Input`, `NotificationQueue`, and modal popup layers) as implemented in `ui/game_window.hpp`.
4. **Add Visual & Audio Customization**: Replace flat stone fills with `sf::Texture` assets (`stone.setTexture(...)`), add looping background music via `sf::Music` (`setLooping(true)`), and connect volume sliders to `setVolume(value * 100.f)`.
5. **Integrate Save/Load & AI Opponents**: Persist move histories to disk (using `FILE*` with `fprintf`/`fscanf` in `Game::saveGame` / `Game::loadGame`, paired with directory listing via `<filesystem>` or Win32 `FindFirstFile` in `controller/systemutil.cpp`), and connect the turn handler to AI modules (`MCTSRandomAI` and `MinimaxAI`) that evaluate board states through the same framework-independent engine interface.
