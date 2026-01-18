/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:51 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:52 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <math.h>

// player starting position and movement speed
// initializes player defaults and movement parameters
void	init_player(t_data *data)
{
	data->mlx.player.center_x = 0.0;
	data->mlx.player.center_y = 0.0;
	data->mlx.player.speed = 0.8;
	data->mlx.player.radius = BLOCK_SIZE * 0.2;
	data->mlx.player.color = ft_pixel(255, 0, 0, 255);
	data->mlx.player.marker_color = ft_pixel(255, 255, 0, 255);
	data->mlx.player.already_initialized = 0;
	data->mlx.player.pi = acos(-1.0);
	data->mlx.player.rotation_speed = 0.01;
	data->mlx.player.field_of_view = 0.66;
	data->mlx.player.jump_offset = 0.0;
	data->mlx.player.jump_vel = 0.0;
	data->mlx.player.jumping = 0;
	data->mlx.player.jump_pressed = 0;
	data->mlx.player.swing_frame = 0;
	data->mlx.player.swinging = 0;
	data->mlx.player.swing_pressed = 0;
	data->mlx.player.idle_frame = 0;
	data->mlx.player.idle_tick = 0;
	data->mlx.player.door_pressed = 1;
	data->mlx.player.mouse_x = 0.0;
	data->mlx.player.mouse_y = 0.0;
	data->mlx.player.mouse_init = 0;
	data->mlx.player.mouse_locked = 1;
	data->mlx.player.mouse_toggle = 0;
}
