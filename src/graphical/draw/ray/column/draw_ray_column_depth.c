
#include "cub3d.h"
#include "graphical.h"

// ray_store_depth_buffer
void	ray_store_depth_buffer(t_data *data, t_raycol *rc, int x)
{
	double	depth;
	int		i;

	if (!data->mlx.zbuffer)
		return ;
	depth = rc->dist;
	if (depth <= 0.0)
		depth = 1e30;
	i = 0;
	while (i < rc->door_count)
	{
		if (rc->door_dist_list[i] > 0.0 && rc->door_dist_list[i] < depth)
			depth = rc->door_dist_list[i];
		i++;
	}
	data->mlx.zbuffer[x] = depth;
}
