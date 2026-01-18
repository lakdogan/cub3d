/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_door_overlay_init_bonus.c                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:25 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:25 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// door_overlay_idx
static int	door_overlay_idx(int x, int i)
{
	return (x * DOOR_OVERLAYS + i);
}

// door_overlay_init_raycol
void	door_overlay_init_raycol(t_data *data, t_raycol *rc, int x, int i)
{
	int	idx;

	idx = door_overlay_idx(x, i);
	rc->data = data;
	rc->img = data->mlx.world.img;
	rc->x = x;
	rc->camera_x = 2.0 * x / (double)rc->img->width - 1.0;
	rc->ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x
		* rc->camera_x;
	rc->ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y
		* rc->camera_x;
	rc->dist = data->mlx.door_dist[idx];
	rc->side = data->mlx.door_side[idx];
	rc->map_x = data->mlx.door_map_x[idx];
	rc->map_y = data->mlx.door_map_y[idx];
	rc->jump_offset = ray_jump_offset(data, rc->dist);
	rc->skip_alpha = 1;
}
