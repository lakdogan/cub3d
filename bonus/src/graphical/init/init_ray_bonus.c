/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_ray_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:57 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:58 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// computes delta distances for dda
static void	ray_set_deltas(t_ray *r)
{
	r->delta_x = 1e30;
	r->delta_y = 1e30;
	if (r->ray_dir_x != 0.0)
		r->delta_x = fabs(1.0 / r->ray_dir_x);
	if (r->ray_dir_y != 0.0)
		r->delta_y = fabs(1.0 / r->ray_dir_y);
}

// sets dda steps and initial side distances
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

// initializes ray values for dda traversal
void	ray_init(t_data *data, t_ray *r, double ray_dir_x, double ray_dir_y)
{
	r->pos_x = data->mlx.player.pos_x;
	r->pos_y = data->mlx.player.pos_y;
	r->ray_dir_x = ray_dir_x;
	r->ray_dir_y = ray_dir_y;
	r->map_x = (int)r->pos_x;
	r->map_y = (int)r->pos_y;
	r->hit = 0;
	r->side = 0;
	ray_set_deltas(r);
	ray_set_steps_and_sides(r);
}
