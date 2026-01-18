/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_player_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:46 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:46 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <math.h>

// sets player direction from map char
static void	init_player_dir(t_data *data, char dir)
{
	if (dir == EAST)
		data->mlx.player.angle = 0.0;
	else if (dir == NORTH)
		data->mlx.player.angle = -data->mlx.player.pi / 2;
	else if (dir == WEST)
		data->mlx.player.angle = data->mlx.player.pi;
	else if (dir == SOUTH)
		data->mlx.player.angle = data->mlx.player.pi / 2;
	else
		return ;
	data->mlx.player.dir_x = cos(data->mlx.player.angle);
	data->mlx.player.dir_y = sin(data->mlx.player.angle);
}

// initializes player position from map tile
static void	init_player_position(t_data *data, char c, int x, int y)
{
	if ((c == 'N' || c == 'S' || c == 'E' || c == 'W')
		&& !data->mlx.player.already_initialized)
	{
		data->mlx.player.already_initialized = 1;
		data->mlx.player.center_x = x * BLOCK_SIZE + BLOCK_SIZE / 2;
		data->mlx.player.center_y = y * BLOCK_SIZE + BLOCK_SIZE / 2;
		data->mlx.player.start_view_direction = c;
		init_player_dir(data, c);
		data->mlx.player.plane_x = -data->mlx.player.dir_y
			* data->mlx.player.field_of_view;
		data->mlx.player.plane_y = data->mlx.player.dir_x
			* data->mlx.player.field_of_view;
		data->mlx.player.pixel_x = (int)data->mlx.player.center_x;
		data->mlx.player.pixel_y = (int)data->mlx.player.center_y;
	}
}

// searches the map for a player start if needed
void	init_player_if_needed(t_data *data)
{
	int		y;
	int		x;
	char	c;

	if (data->mlx.player.already_initialized)
		return ;
	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			c = data->map.grid[y][x];
			init_player_position(data, c, x, y);
			if (data->mlx.player.already_initialized)
				return ;
			x++;
		}
		y++;
	}
}
