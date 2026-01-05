
#include "cub3d.h"
#include "graphical.h"

// draw_zombie_sprite
void	draw_zombie_sprite(t_data *data)
{
	t_zombie_draw	dr;

	dr.data = data;
	dr.z = &data->mlx.zombie;
	if (!dr.z->active || !data->mlx.player.already_initialized)
		return ;
	if (!data->mlx.zbuffer)
		return ;
	if (!zombie_draw_pick_texture(&dr))
		return ;
	if (!zombie_draw_project(&dr))
		return ;
	if (!zombie_draw_size(&dr))
		return ;
	zombie_draw_offsets(&dr);
	zombie_draw_limits(&dr);
	zombie_draw_stripes(&dr);
}
