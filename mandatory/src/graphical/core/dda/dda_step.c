/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_step.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:11 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:12 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

// ray_step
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

// ray_map_cell
static int	ray_map_cell(t_data *data, t_ray *r, char *c)
{
	if (!data->map.grid || !data->map.grid[r->map_y])
		return (0);
	if (!data->map.grid[r->map_y][r->map_x])
		return (0);
	*c = data->map.grid[r->map_y][r->map_x];
	return (1);
}

// ray_origin_outside
static int	ray_origin_outside(t_data *data, t_ray *r)
{
	double	max_x;
	double	max_y;

	max_x = (double)data->map.width;
	max_y = (double)data->map.height;
	if (r->pos_x < 0.0 || r->pos_y < 0.0)
		return (1);
	if (r->pos_x >= max_x || r->pos_y >= max_y)
		return (1);
	return (0);
}

// ray_can_enter_map
static int	ray_can_enter_map(t_data *data, t_ray *r)
{
	double	max_x;
	double	max_y;

	max_x = (double)data->map.width;
	max_y = (double)data->map.height;
	if (r->ray_dir_x == 0.0
		&& (r->pos_x < 0.0 || r->pos_x >= max_x))
		return (0);
	if (r->ray_dir_y == 0.0
		&& (r->pos_y < 0.0 || r->pos_y >= max_y))
		return (0);
	if (r->pos_x < 0.0 && r->ray_dir_x <= 0.0)
		return (0);
	if (r->pos_x >= max_x && r->ray_dir_x >= 0.0)
		return (0);
	if (r->pos_y < 0.0 && r->ray_dir_y <= 0.0)
		return (0);
	if (r->pos_y >= max_y && r->ray_dir_y >= 0.0)
		return (0);
	return (1);
}

// ray_step_cell
int	ray_step_cell(t_data *data, t_raycol *rc, t_ray *r)
{
	char	c;

	(void)rc;
	ray_step(r);
	if (!in_bounds(data, r->map_x, r->map_y))
	{
		if (!ray_origin_outside(data, r))
		{
			r->hit = 1;
			return (0);
		}
		if (!ray_can_enter_map(data, r))
			return (-1);
		return (0);
	}
	if (!ray_map_cell(data, r, &c))
		return (-1);
	if (is_wall_at(data, r->map_x, r->map_y))
		r->hit = 1;
	return (0);
}
