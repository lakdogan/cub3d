/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_init_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:24 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:25 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d_bonus.h"
#include "../../../../../includes/graphical_bonus.h"

// init_raycol
void	init_raycol(t_data *data, mlx_image_t *img, t_raycol *rc, int x)
{
	rc->data = data;
	rc->img = img;
	rc->x = x;
	rc->camera_x = 2.0 * x / (double)img->width - 1.0;
	rc->ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x
		* rc->camera_x;
	rc->ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y
		* rc->camera_x;
	rc->side = 0;
	rc->map_x = -1;
	rc->map_y = -1;
	rc->door_count = 0;
	rc->skip_alpha = 0;
}
