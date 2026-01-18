/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_rotate_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:18:35 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:35 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// rotates the player view to the left
void	rotate_left(t_data *data, double old_dir_x, double old_plane_x,
		double rot)
{
	data->mlx.player.dir_x = data->mlx.player.dir_x * cos(-rot)
		- data->mlx.player.dir_y * sin(-rot);
	data->mlx.player.dir_y = old_dir_x * sin(-rot) + data->mlx.player.dir_y
		* cos(-rot);
	data->mlx.player.plane_x = data->mlx.player.plane_x * cos(-rot)
		- data->mlx.player.plane_y * sin(-rot);
	data->mlx.player.plane_y = old_plane_x * sin(-rot)
		+ data->mlx.player.plane_y * cos(-rot);
}

// rotates the player view to the right
void	rotate_right(t_data *data, double old_dir_x, double old_plane_x,
		double rot)
{
	data->mlx.player.dir_x = data->mlx.player.dir_x * cos(rot)
		- data->mlx.player.dir_y * sin(rot);
	data->mlx.player.dir_y = old_dir_x * sin(rot) + data->mlx.player.dir_y
		* cos(rot);
	data->mlx.player.plane_x = data->mlx.player.plane_x * cos(rot)
		- data->mlx.player.plane_y * sin(rot);
	data->mlx.player.plane_y = old_plane_x * sin(rot) + data->mlx.player.plane_y
		* cos(rot);
}
