/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_draw_project_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:15 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:16 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <math.h>

// zombie_draw_project
int	zombie_draw_project(t_zombie_draw *dr)
{
	double	det;
	double	inv_det;

	dr->sprite_x = (dr->z->center_x - dr->data->mlx.player.center_x)
		/ (double)BLOCK_SIZE;
	dr->sprite_y = (dr->z->center_y - dr->data->mlx.player.center_y)
		/ (double)BLOCK_SIZE;
	det = dr->data->mlx.player.plane_x * dr->data->mlx.player.dir_y
		- dr->data->mlx.player.dir_x * dr->data->mlx.player.plane_y;
	if (fabs(det) < 1e-6)
		return (0);
	inv_det = 1.0 / det;
	dr->transform_x = inv_det * (dr->data->mlx.player.dir_y * dr->sprite_x
			- dr->data->mlx.player.dir_x * dr->sprite_y);
	dr->transform_y = inv_det * (-dr->data->mlx.player.plane_y * dr->sprite_x
			+ dr->data->mlx.player.plane_x * dr->sprite_y);
	if (dr->transform_y <= 0.05)
		return (0);
	dr->screen_x = (int)((double)WIDTH / 2.0
			* (1.0 + dr->transform_x / dr->transform_y));
	return (1);
}
