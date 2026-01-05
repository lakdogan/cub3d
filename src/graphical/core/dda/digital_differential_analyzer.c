
#include "cub3d.h"
#include "graphical.h"

// cast_ray_dda
double	cast_ray_dda(t_data *data, t_raycol *rc)
{
	t_ray	r;

	rc->door_count = 0;
	ray_init(data, &r, rc->ray_dir_x, rc->ray_dir_y);
	while (!r.hit)
	{
		if (ray_step_cell(data, rc, &r) < 0)
			return (-1.0);
	}
	return (ray_finish(rc, &r));
}
