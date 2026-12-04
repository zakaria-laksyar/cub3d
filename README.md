# cub3D

A 42 School project inspired by Wolfenstein 3D. cub3D is a first-person 3D maze renderer written in C using raycasting and the MiniLibX graphics library.

## Features

- Real-time raycasting and textured walls.
- Player movement and camera rotation.
- Map parsing and validation using `.cub` files.
- Configurable wall textures, floor and ceiling colors.
- Separate mandatory and bonus versions.
- Minimap in the bonus version.
- AddressSanitizer enabled for memory debugging.

## Requirements

- Linux or a Linux environment with an X11 display.
- C compiler (`cc`), Make and MiniLibX in the `mlx/` directory.
- X11, Xext, math and zlib libraries.

On Ubuntu/Debian, install the dependencies:

```bash
sudo apt update
sudo apt install build-essential libx11-dev libxext-dev zlib1g-dev
```

If you are using a 42 School workstation without sudo, the dependencies must already be installed or provided by the administrator.

## Installation and compilation

From the root of the repository, build the mandatory version:

```bash
make
```

Build the bonus version:

```bash
make bonus
```

The Makefile automatically builds MiniLibX when its static library is missing. The executables are `cub3D` and `cub3D_bonus`, respectively.

## Usage

```bash
./cub3D path/to/map.cub
```

For the bonus version:

```bash
./cub3D_bonus path/to/map.cub
```

Replace `path/to/map.cub` with the actual path to your map file. Run the program in an environment with a working graphical display.

### Controls

The standard cub3D controls are:

| Key | Action |
| --- | --- |
| W | Move forward |
| S | Move backward |
| A | Move left |
| D | Move right |
| Left arrow | Rotate left |
| Right arrow | Rotate right |
| Esc | Exit |

Actual key bindings depend on the implementation in `input.c` and `input_bonus.c`.

## Map format

A `.cub` file defines four wall textures, floor and ceiling colors, and the layout of the maze.

```text
NO ./textures/north.xpm
SO ./textures/south.xpm
WE ./textures/west.xpm
EA ./textures/east.xpm

F 100,100,100
C 135,206,235

1111111
1000001
100N001
1000001
1111111
```

Texture paths above are examples and must point to existing texture files.

| Symbol | Meaning |
| --- | --- |
| `1` | Wall |
| `0` | Walkable space |
| `N`, `S`, `E`, `W` | Player starting position and orientation |
| Space | Outside or unused map area |

The map must be enclosed by walls, contain exactly one player starting position, and use valid texture paths and RGB values between 0 and 255.

## Project structure

```text
.
├── Makefile
├── mlx/                     # MiniLibX graphics library
├── mandatory/
│   ├── cub3d.h
│   ├── main.c
│   ├── parsing.c
│   ├── utils/               # Map parsing and validation
│   ├── libft_utils/         # Utility functions
│   ├── helpers/             # Shared helper functions
│   └── raycast/             # Rendering, player and input
└── bonus/
    ├── cub3d_bonus.h
    ├── main_bonus.c
    ├── parsing_bonus.c
    ├── utils_bonus/
    ├── libft_utils_bonus/
    ├── helpers_bonus/
    └── raycast_bonus/       # Raycasting and minimap rendering
```

## How raycasting works

Raycasting creates a 3D perspective from a two-dimensional map. For each vertical screen column, a ray is projected from the player's position until it intersects a wall. The distance to that wall determines the height of the rendered wall slice. Wall textures and floor and ceiling colors complete the scene.

## Makefile commands

| Command | Description |
| --- | --- |
| `make` or `make all` | Build the mandatory executable. |
| `make bonus` | Build the bonus executable. |
| `make clean` | Remove both versions' object files and clean MiniLibX build files. |
| `make clean_mandatory` | Remove mandatory object files. |
| `make clean_bonus` | Remove bonus object files. |
| `make fclean` | Remove both executables and their object files. |
| `make fclean_mandatory` | Remove mandatory executable and object files. |
| `make fclean_bonus` | Remove bonus executable and object files. |
| `make re` | Remove both versions' executables and objects, then rebuild the mandatory version. |

To rebuild the bonus version from scratch:

```bash
make fclean_bonus
make bonus
```

## Compilation flags

```text
-Wall -Wextra -Werror -fsanitize=address -g
```

These flags enable compiler warnings, treat warnings as errors, enable AddressSanitizer to detect memory errors, and include debugging information.

## Learning objectives

- Graphics programming in C with MiniLibX.
- Raycasting and basic 3D mathematics.
- File parsing and input validation.
- Event handling and real-time rendering.
- Memory management and debugging.

## Acknowledgements

Developed as part of the 42 School curriculum, inspired by Wolfenstein 3D.
