# Geometry Simulator

An interactive computational geometry sandbox written in C with SDL3. Place points on a canvas, then watch convex hull algorithms build the result, step by step.

<!-- Add a screenshot or GIF here: ![Demo](docs/demo.gif) -->

## Features

- Add points with the mouse, select them one by one or with a selection rectangle, and delete them
- Compute the convex hull of all points, or of the selected points only
- Two playback modes:
  - **Default**: quick animation of the hull being built
  - **Step by Step**: pause, move back and forth, change the speed, and read an explanation of each step
- Link points with line segments

## Algorithms

| Algorithm | Complexity | Status |
|---|---|---|
| Graham scan | O(n²) here (insertion sort); O(n log n) with an optimal sort | Implemented |
| Jarvis march (gift wrapping) | O(nh), h = number of hull vertices | Implemented |
| Andrew's monotone chain | O(n log n) | Planned |
| Delaunay triangulation | | Planned |
| Voronoi diagram | | Planned |

## Controls

| Input | Action |
|---|---|
| Left click on empty space | Add a point |
| Left click on a point | Select / unselect it |
| Hold Left Ctrl + move the mouse | Rectangle selection |
| Backspace | Quit |

In **Step by Step** mode:

| Key | Action |
|---|---|
| Space | Play / pause |
| Left / Right | Previous / next step |
| Up / Down | Faster / slower |
| Escape | Leave the playback |

### Toolbar

| Button | Action |
|---|---|
| ConvexHull | Choose an algorithm and a playback mode |
| ClearCH | Remove the hull |
| ClearGrid | Remove all points |
| Delete | Delete the selected points (remove the hull first) |
| DrawLine / ClearLine | Show / hide segments between points |
| Unselect | Unselect all points |
| DelauTriang, VoronoiDiag | Not implemented yet |

## Build on Linux (Ubuntu, Debian, WSL)

On WSL, you need WSLg (Windows 11, or a recent WSL on Windows 10) to display the window.

### 1. Install the tools and libraries

```bash
sudo apt update
sudo apt install build-essential cmake pkg-config git \
    libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev \
    libxss-dev libxtst-dev libxkbcommon-dev libwayland-dev libdecor-0-dev \
    libegl1-mesa-dev libgl1-mesa-dev libdrm-dev libgbm-dev \
    libfreetype-dev libharfbuzz-dev
```

### 2. Build and install SDL3, SDL3_image and SDL3_ttf

Run these in order, as SDL3 must be installed first:

```bash
cd ~
git clone --depth 1 --branch release-3.4.20 https://github.com/libsdl-org/SDL.git SDL3
git clone --depth 1 --branch release-3.4.8 https://github.com/libsdl-org/SDL_image.git SDL3_image
git clone --depth 1 --branch release-3.2.2 https://github.com/libsdl-org/SDL_ttf.git SDL3_ttf

for lib in SDL3 SDL3_image SDL3_ttf; do
    cmake -S $lib -B $lib/build &&
    cmake --build $lib/build -j"$(nproc)" &&
    sudo cmake --install $lib/build --prefix /usr/local || break
done
sudo ldconfig
```

Check the installation:

```bash
pkg-config --modversion sdl3 sdl3-image sdl3-ttf
```

If a package is not found, add `/usr/local/lib/pkgconfig` to `PKG_CONFIG_PATH`.

### 3. Compile and run

From the project root:

```bash
make        # builds run_files/linux/main
make run    # builds if needed, then runs
make clean  # removes object files and the Linux executable
```

## Build on Windows (MinGW-w64)

### Requirements

- GCC (MinGW-w64), for example the one shipped with Strawberry Perl
- [SDL3](https://github.com/libsdl-org/SDL/releases) (tested version: 3.4.20)
- [SDL3_image](https://github.com/libsdl-org/SDL_image/releases) (3.4.8)
- [SDL3_ttf](https://github.com/libsdl-org/SDL_ttf/releases) (3.2.2)

### Compile

From the project root, in PowerShell (adjust the paths to your installation):

```powershell
$SDL = "C:/SDL3_lib/SDL3-3.4.20/x86_64-w64-mingw32"
$IMG = "C:/SDL3_lib/SDL3_image-3.4.8/x86_64-w64-mingw32"
$TTF = "C:/SDL3_lib/SDL3_ttf-3.2.2/x86_64-w64-mingw32"

mkdir -Force run_files/windows
gcc -g main.c src/data_structures/list.c src/geometry/convex_hull/convex_hull.c `
    src/graphics/ButtonNoticePoint.c src/graphics/game.c src/graphics/Point.c src/graphics/steps.c `
    "-I$SDL/include" "-I$IMG/include" "-I$TTF/include" `
    "-L$SDL/lib" "-L$IMG/lib" "-L$TTF/lib" `
    -lSDL3_ttf -lSDL3_image -lSDL3 -o run_files/windows/main.exe
```

Copy `SDL3.dll`, `SDL3_image.dll` and `SDL3_ttf.dll` (found in each library's `bin/` folder) into `run_files/windows/`, then run:

```powershell
./run_files/windows/main.exe
```

The executable must stay in `run_files/windows/`, because it loads `../../images` and `../../fonts` relative to its own location.

## Project structure

```
.
├── main.c, main.h
├── Makefile               # Linux build
├── src/
│   ├── data_structures/   # linked list
│   ├── geometry/
│   │   └── convex_hull/   # Graham scan, Jarvis march
│   └── graphics/          # window, events, UI, step-by-step playback
├── images/
├── fonts/
└── run_files/
    ├── linux/             # main
    └── windows/           # main.exe and the SDL DLLs
```
