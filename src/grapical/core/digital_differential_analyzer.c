#include "cub3d.h"
#include "graphical.h"

// advances one dda step
static void	ray_step(t_ray *r)
{
	if (r->side_x < r->side_y)
	{
		r->side_x += r->delta_x;
		r->map_x += r->step_x;
		r->side = 0;
	}
	else
	{
		r->side_y += r->delta_y;
		r->map_y += r->step_y;
		r->side = 1;
	}
}

// computes perpendicular wall distance
static double	ray_get_dist(t_ray *r)
{
	if (r->side == 0)
		return (r->side_x - r->delta_x);
	return (r->side_y - r->delta_y);
}

// casts a ray using dda and returns distance
double	cast_ray_dda(t_data *data, double ray_dir_x, double ray_dir_y,
		int *side)
{
	t_ray	r;

	ray_init(data, &r, ray_dir_x, ray_dir_y);
	while (!r.hit)
	{
		ray_step(&r);
		if (!in_bounds(data, r.map_x, r.map_y))
			return (-1.0);
		if (is_wall_at(data, r.map_x, r.map_y))
			r.hit = 1;
	}
	*side = r.side;
	return (ray_get_dist(&r));
}
