/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_step_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:11 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:12 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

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

// ray_is_door
static int	ray_is_door(char c)
{
	if (c != DOOR_CLOSED)
		return (0);
	return (1);
}

// ray_store_door_hit
static void	ray_store_door_hit(t_raycol *rc, t_ray *r)
{
	int		i;
	double	dist;

	if (rc->door_count >= DOOR_OVERLAYS)
		return ;
	i = rc->door_count;
	dist = ray_dist(r);
	rc->door_map_x_list[i] = r->map_x;
	rc->door_map_y_list[i] = r->map_y;
	rc->door_side_list[i] = r->side;
	rc->door_dist_list[i] = dist;
	rc->door_count++;
}

// ray_step_cell
int	ray_step_cell(t_data *data, t_raycol *rc, t_ray *r)
{
	char	c;

	ray_step(r);
	if (!in_bounds(data, r->map_x, r->map_y)
		|| !ray_map_cell(data, r, &c))
		return (-1);
	if (ray_is_door(c))
	{
		if (door_state(data, r->map_x, r->map_y) == DOOR_STATE_OPEN)
			return (0);
		if (door_offset(data, r->map_x, r->map_y) > 0.0)
		{
			ray_store_door_hit(rc, r);
			return (0);
		}
		r->hit = 1;
	}
	else if (is_wall_at(data, r->map_x, r->map_y))
		r->hit = 1;
	return (0);
}
