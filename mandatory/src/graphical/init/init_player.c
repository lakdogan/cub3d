/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:51 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:52 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d.h"
#include "../../../includes/graphical.h"
#include <math.h>

// player starting position and movement speed
// initializes player defaults and movement parameters
void	init_player(t_data *data)
{
	data->mlx.player.center_x = 0.0;
	data->mlx.player.center_y = 0.0;
	data->mlx.player.speed = 0.8;
	data->mlx.player.already_initialized = 0;
	data->mlx.player.pi = acos(-1.0);
	data->mlx.player.rotation_speed = 0.01;
	data->mlx.player.field_of_view = 0.66;
}
