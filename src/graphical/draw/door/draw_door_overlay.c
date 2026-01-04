
#include "cub3d.h"
#include "graphical.h"

void	draw_door_column(t_data *data, int x);

// draw_door_overlay
void	draw_door_overlay(t_data *data)
{
	int	x;

	if (!data->mlx.door_hits)
		return ;
	x = 0;
	while (x < (int)data->mlx.world.img->width)
	{
		if (data->mlx.door_hits[x])
			draw_door_column(data, x);
		x++;
	}
}
