#include "cub3d.h"
#include "graphical.h"

static void	ray_set_deltas(t_ray *r)
{
	r->delta_x = 1e30;
	r->delta_y = 1e30;
	if (r->ray_dir_x != 0.0)
		r->delta_x = fabs(1.0 / r->ray_dir_x);
	if (r->ray_dir_y != 0.0)
		r->delta_y = fabs(1.0 / r->ray_dir_y);
}

static void	ray_set_steps_and_sides(t_ray *r)
{
	if (r->ray_dir_x < 0.0)
	{
		r->step_x = -1;
		r->side_x = (r->pos_x - (double)r->map_x) * r->delta_x;
	}
	else
	{
		r->step_x = 1;
		r->side_x = ((double)r->map_x + 1.0 - r->pos_x) * r->delta_x;
	}
	if (r->ray_dir_y < 0.0)
	{
		r->step_y = -1;
		r->side_y = (r->pos_y - (double)r->map_y) * r->delta_y;
	}
	else
	{
		r->step_y = 1;
		r->side_y = ((double)r->map_y + 1.0 - r->pos_y) * r->delta_y;
	}
}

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

static double	ray_get_dist(t_ray *r)
{
	if (r->side == 0)
		return (r->side_x - r->delta_x);
	return (r->side_y - r->delta_y);
}

double	cast_ray_dda(t_data *data, double ray_dir_x, double ray_dir_y)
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
	return (ray_get_dist(&r));
}
