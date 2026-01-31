*This project has been created as part of the 42 curriculum by lakdogan, dabierma.*

# cub3D (Bonus)

## Description
The bonus build extends the mandatory raycaster with additional gameplay and
rendering features such as doors, minimap, mouse look, jumping, a weapon swing,
and a zombie enemy.

## Instructions
Build:
```bash
make bonus
```

Run:
```bash
./cub3d maps/bonus.cub
# or
./cub3d maps/bonusV2.cub
```

Controls:
- W/A/S/D: move
- Left/Right Arrow: rotate
- Mouse: look around (when locked)
- L: toggle mouse lock
- SPACE: jump
- E: open door
- Left Mouse: swing weapon
- TAB: full minimap view
- ESC: quit

Bonus features:
- Textured floor and sky (F/C can be texture paths or RGB)
- Doors with animation (tile `2`, open with `E`)
- Minimap (hold `TAB` for full map view)
- Mouse look (toggle lock with `L`)
- Jumping and weapon swing
- Zombie enemy (`Z`) with basic bfs non diagonal greedy path finding 

Map format additions:
- `2` closed door (interactive)
- `Z` zombie spawn
- `F` and `C` can be `r,g,b` or `.xpm42` paths (C used as sky)

## Resources
Classic references:
- Youtubename: 3DSage , “Make Your Own Raycaster" tutorial - series
- Wolfenstein 3D style raycasting articles
- MLX42 documentation (for windowing and image APIs)

AI usage:
- Parsing memory leaks identification by reading valgrind output
- to learn the mathematical parts
- texture generation