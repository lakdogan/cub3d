
#include "cub3d.h"
#include "graphical.h"

// zombie_draw_pick_texture
int	zombie_draw_pick_texture(t_zombie_draw *dr)
{
	int	idx;

	if ((dr->z->dying || dr->z->death_done)
		&& dr->data->mlx.zombie_dead_tex[0])
	{
		idx = dr->z->death_frame;
		if (idx < 0)
			idx = 0;
		if (idx >= ZOMBIE_DEATH_FRAMES)
			idx = ZOMBIE_DEATH_FRAMES - 1;
		dr->tex = dr->data->mlx.zombie_dead_tex[idx];
	}
	else
		dr->tex = dr->data->mlx.zombie_tex[0][dr->z->frame];
	if (!dr->tex || dr->tex->width == 0 || dr->tex->height == 0)
		return (0);
	dr->pix = dr->tex->pixels;
	return (1);
}
