# Maitreya's Quest

Maitreya's Quest is a graphical adventure game written in C with SDL3. It adapts my original Go text adventure and draws inspiration from the 16-color EGA graphics of early Sierra On-Line AGI games.

The game is in early development.

## Local setup

Install Git, Clang, Make, `pkg-config`, and the SDL3 development libraries. The game requires **SDL 3.4.0 or later** for PNG loading. The default build uses Clang's AddressSanitizer and UndefinedBehaviorSanitizer runtimes.

Clone the repository and check the SDL version that Make will use.

```sh
git clone https://github.com/bobbythree/graphics_engine.git
cd graphics_engine
pkg-config --modversion sdl3
```

Build and launch from this directory so the game can load its sprite sheets from `assets/`.

## Build and run

### Linux

Use an SDL3 build that supports your desktop session. SDL selects the video driver automatically when you launch the executable directly.

```sh
make
./graphics_engine
```

To select a driver explicitly, use `make run` for X11 or `make run-wayland` for Wayland. The Linux build and headless startup have been tested. Graphical startup on X11 and Wayland remains unverified.

### macOS (untested)

Xcode Command Line Tools provide Clang and Make. Install SDL3 and `pkg-config` through your package manager. Launch the executable directly because the Makefile's run targets select Linux video drivers.

```sh
make
./graphics_engine
```

### Windows (untested)

Use the MSYS2 CLANG64 shell for setup, building, and launching. Install the dependencies for that environment and keep `SDL3.dll` on your PATH or beside the executable. The command below sets the `.exe` target and omits the default sanitizer flags.

```sh
make TARGET=graphics_engine.exe CFLAGS="-g -O0 -Wall -Wextra"
./graphics_engine.exe
```
