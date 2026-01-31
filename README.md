*This project has been created as part of the 42 curriculum by lakdogan, dabierma.*

# cub3D (Mandatory)

## Description
cub3D is a 42 school project that implements a minimal 3D renderer using
raycasting (in the spirit of early Wolfenstein 3D). It parses a `.cub` map file,
loads textures and colors, and renders a first-person view with movement and
collision.

## Instructions
Build:
```bash
make
```

Run:
```bash
./cub3d maps/mandatory.cub
```

Controls:
- W/A/S/D: move
- Left/Right Arrow: rotate
- ESC: quit

Map format (.cub):
- Header:
  - `NO`, `SO`, `WE`, `EA` texture paths (`.xpm42`)
  - `F r,g,b` floor color
  - `C r,g,b` ceiling color
- Grid tiles:
  - `1` wall
  - `0` empty space
  - `N/S/E/W` player start + direction
  - spaces or tabs are allowed as padding

Rules:
- exactly one player start
- the map must be closed (no open edges)

## Resources
Classic references:
- Youtubename: 3DSage , “Make Your Own Raycaster" tutorial - series
- Wolfenstein 3D style raycasting articles
- MLX42 documentation (for windowing and image APIs)

AI usage:
- Parsing memory leaks identification by reading valgrind output
- to learn the mathematical parts
- texture generation