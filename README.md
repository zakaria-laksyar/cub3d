# cub3D

cub3D is a first-person maze renderer written in C for 42 School and inspired by Wolfenstein 3D. It uses raycasting to draw textured walls from a 2D map. The bonus version adds a minimap and mouse look.

## 1. Install the build tools

The Makefile automatically builds the bundled MiniLibX for your platform.

### Linux

On Debian or Ubuntu, install the compiler, Make, and the X11 development libraries.

```sh
sudo apt update
sudo apt install git build-essential libx11-dev libxext-dev zlib1g-dev
```

Run the game from a graphical session with X11 or XWayland available.

### macOS

Install the Xcode Command Line Tools. They include the C and Swift compilers used by the native Metal version of MiniLibX.

```sh
xcode-select --install
```

## 2. Get the project

If you already have a copy, open a terminal in the directory that contains the `Makefile`. Otherwise, clone the repository and enter it.

```sh
git clone https://github.com/zakaria-laksyar/cub3d.git
cd cub3d
```

## 3. Build and run

Build the mandatory version and open the bundled [hyper.cub](hyper.cub) map.

```sh
make
./cub3D hyper.cub
```

For mouse look and the minimap, build the bonus version and try [hard_map.cub](hard_map.cub).

```sh
make bonus
./cub3D_bonus hard_map.cub
```

Both executables accept either map. Run them from the repository root so the relative paths in the maps resolve to the `Textures/` directory.

## Controls

| Input | Action |
| --- | --- |
| **W** / **S** | Move forward / backward |
| **A** / **D** | Strafe left / right |
| **←** / **→** | Turn left / right |
| **Mouse** | Turn left / right in the bonus version |
| **Esc** | Quit |

## Create a map

Run this from the repository root to create `my_map.cub` with the included textures and open it.

```sh
printf '%s' 'NO Textures/1.xpm
SO Textures/2.xpm
WE Textures/3.xpm
EA Textures/4.xpm
F 100,100,100
C 135,206,235

1111111
1000001
1011001
100N001
1111111' > my_map.cub

./cub3D my_map.cub
```

- Put the six settings before the maze. Use one XPM path for each wall direction (`NO`, `SO`, `WE`, `EA`), one floor color (`F`), and one ceiling color (`C`). Write colors as three comma-separated integers from 0 to 255.
- Use `1` for walls, `0` for walkable tiles, and spaces for the void outside the maze. Enclose the walkable area with walls and keep the map rows together.
- Place exactly one player marker. Use `N`, `S`, `E`, or `W` to set the starting direction.
- End the file immediately after the last tile. The parser rejects a trailing newline.
- Relative texture paths resolve from the directory where you launch the executable.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| The compiler cannot find X11 headers on Linux | Install the development packages in the Linux setup step and rerun `make`. |
| `Could not initialize MiniLibX` on Linux | Launch the game from a terminal in a graphical session with access to an X11 display. |
| macOS cannot load `libmlx.dylib` | Run `make clean` followed by `make` or `make bonus`. Keep `minilibx_mms_20200219/libmlx.dylib` in its original location relative to the executable. |
| `failed to open texture` | Run from the repository root for the bundled maps. For a custom map, check the texture paths and capitalization. |
| `invalid map` or `invalid elements number` | Check the six settings, the wall boundary, the single player marker, and the end of the file against the example above. |

## Make targets

| Command | Effect |
| --- | --- |
| `make` | Build `cub3D`. |
| `make bonus` | Build `cub3D_bonus`. |
| `make clean` | Remove project object files and clean the selected MiniLibX build. |
| `make fclean` | Remove both executables and their project object files. |
| `make re` | Remove both executables and their project object files, then rebuild `cub3D`. |

## Source layout

| Path | Contents |
| --- | --- |
| `mandatory/` | Map parsing, raycasting, and keyboard controls |
| `bonus/` | Bonus build with a minimap and mouse input |
| `Textures/` | XPM wall textures used by the sample maps |
| `mlx/` | X11 MiniLibX for Linux |
| `minilibx_mms_20200219/` | Native Metal MiniLibX for macOS |
