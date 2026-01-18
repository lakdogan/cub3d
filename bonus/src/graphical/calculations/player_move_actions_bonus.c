/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_move_actions_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:18:38 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:39 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// moves the player forward along the direction vector
void	move_forwards(t_data *data)
{
	double	next_x;
	double	next_y;

	next_x = data->mlx.player.center_x + data->mlx.player.dir_x
		* data->mlx.player.speed;
	next_y = data->mlx.player.center_y + data->mlx.player.dir_y
		* data->mlx.player.speed;
	try_move(data, next_x, next_y);
}

// moves the player backward along the direction vector
void	move_backwards(t_data *data)
{
	double	next_x;
	double	next_y;

	next_x = data->mlx.player.center_x - data->mlx.player.dir_x
		* data->mlx.player.speed;
	next_y = data->mlx.player.center_y - data->mlx.player.dir_y
		* data->mlx.player.speed;
	try_move(data, next_x, next_y);
}

// moves the player left along the camera plane
void	move_left_sideways(t_data *data)
{
	double	next_x;
	double	next_y;

	next_x = data->mlx.player.center_x - data->mlx.player.plane_x
		* data->mlx.player.speed;
	next_y = data->mlx.player.center_y - data->mlx.player.plane_y
		* data->mlx.player.speed;
	try_move(data, next_x, next_y);
}

// moves the player right along the camera plane
void	move_right_sideways(t_data *data)
{
	double	next_x;
	double	next_y;

	next_x = data->mlx.player.center_x + data->mlx.player.plane_x
		* data->mlx.player.speed;
	next_y = data->mlx.player.center_y + data->mlx.player.plane_y
		* data->mlx.player.speed;
	try_move(data, next_x, next_y);
}
