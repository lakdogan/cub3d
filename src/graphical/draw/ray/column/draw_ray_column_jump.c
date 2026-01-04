
#include "cub3d.h"
#include "graphical.h"

// ray_jump_offset
int	ray_jump_offset(t_data *data, double dist)
{
	if (dist <= 0.0)
		return (0);
	return ((int)(data->mlx.player.jump_offset / dist));
}
