/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   digital_differential_analyzer.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:06 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:07 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

static int	player_outside_map(t_data *data)
{
	double	x;
	double	y;
	double	max_x;
	double	max_y;

	x = data->mlx.player.pos_x;
	y = data->mlx.player.pos_y;
	max_x = (double)data->map.width;
	max_y = (double)data->map.height;
	if (x < 0.0 || y < 0.0)
		return (1);
	if (x >= max_x || y >= max_y)
		return (1);
	return (0);
}

static int	axis_intersection(double origin, double dir, double max,
		double out[2])
{
	double	t1;
	double	t2;

	out[0] = -1e30;
	out[1] = 1e30;
	if (dir == 0.0)
	{
		if (origin < 0.0 || origin > max)
			return (0);
		return (1);
	}
	t1 = (0.0 - origin) / dir;
	t2 = (max - origin) / dir;
	if (t1 < t2)
	{
		out[0] = t1;
		out[1] = t2;
	}
	else
	{
		out[0] = t2;
		out[1] = t1;
	}
	return (1);
}

static int	ray_bbox_intersection(t_data *data, t_raycol *rc, double *dist,
		int *side)
{
	double	x[2];
	double	y[2];
	double	tmin;
	double	tmax;

	if (!axis_intersection(data->mlx.player.pos_x, rc->ray_dir_x,
			(double)data->map.width, x))
		return (0);
	if (!axis_intersection(data->mlx.player.pos_y, rc->ray_dir_y,
			(double)data->map.height, y))
		return (0);
	tmin = x[0];
	if (y[0] > tmin)
		tmin = y[0];
	tmax = x[1];
	if (y[1] < tmax)
		tmax = y[1];
	if (tmax < tmin || tmax < 0.0)
		return (0);
	if (tmin < 0.0)
		tmin = 0.0;
	*dist = tmin;
	*side = (y[0] > x[0]);
	return (1);
}

// cast_ray_dda
double	cast_ray_dda(t_data *data, t_raycol *rc)
{
	t_ray	r;
	double	dist;
	int		side;

	if (player_outside_map(data))
	{
		if (ray_bbox_intersection(data, rc, &dist, &side))
		{
			rc->side = side;
			return (dist);
		}
		return (-1.0);
	}
	ray_init(data, &r, rc->ray_dir_x, rc->ray_dir_y);
	while (!r.hit)
	{
		if (ray_step_cell(data, rc, &r) < 0)
			return (-1.0);
	}
	return (ray_finish(rc, &r));
}
