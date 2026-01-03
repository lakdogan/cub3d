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

static int	get_map_cell(t_data *data, t_ray *r, char *c)
{
	if (!data->map.grid || !data->map.grid[r->map_y])
		return (0);
	if (!data->map.grid[r->map_y][r->map_x])
		return (0);
	*c = data->map.grid[r->map_y][r->map_x];
	return (1);
}

static int	is_door(char c)
{
	if (c != DOOR_CLOSED)
		return (0);
	return (1);
}

static void	store_door_hit(t_raycol *rc, t_ray *r)
{
	int		i;
	double	dist;

	if (rc->door_count >= DOOR_OVERLAYS)
		return ;
	i = rc->door_count;
	dist = ray_get_dist(r);
	rc->door_map_x_list[i] = r->map_x;
	rc->door_map_y_list[i] = r->map_y;
	rc->door_side_list[i] = r->side;
	rc->door_dist_list[i] = dist;
	rc->door_count++;
}

static int	step_ray(t_data *data, t_raycol *rc, t_ray *r)
{
	char	c;

	ray_step(r);
	if (!in_bounds(data, r->map_x, r->map_y)
		|| !get_map_cell(data, r, &c))
		return (-1);
	if (is_door(c))
	{
		if (door_state(data, r->map_x, r->map_y) == DOOR_STATE_OPEN)
			return (0);
		if (door_offset(data, r->map_x, r->map_y) > 0.0)
		{
			store_door_hit(rc, r);
			return (0);
		}
		r->hit = 1;
	}
	else if (is_wall_at(data, r->map_x, r->map_y))
		r->hit = 1;
	return (0);
}

static double	finish_ray(t_raycol *rc, t_ray *r)
{
	rc->side = r->side;
	rc->map_x = r->map_x;
	rc->map_y = r->map_y;
	return (ray_get_dist(r));
}

// casts a ray using dda and returns distance
double	cast_ray_dda(t_data *data, t_raycol *rc)
{
	t_ray	r;

	rc->door_count = 0;
	ray_init(data, &r, rc->ray_dir_x, rc->ray_dir_y);
	while (!r.hit)
	{
		if (step_ray(data, rc, &r) < 0)
			return (-1.0);
	}
	return (finish_ray(rc, &r));
}
