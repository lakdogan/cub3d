
#include "cub3d.h"
#include "graphical.h"

// draw_weapon
void	draw_weapon(t_data *data)
{
	int				idx;
	mlx_texture_t	*tex;
	t_weapon_draw	wd;

	idx = weapon_frame(data);
	if (idx < 0 || idx >= WEAPON_FRAMES)
		return ;
	tex = data->mlx.weapon_tex[idx];
	if (!tex)
		return ;
	weapon_init_draw(&wd, data, tex);
	weapon_draw_pixels(&wd);
}
