/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   misc_door_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:55 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:56 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// is_door_tile
static int	is_door_tile(t_data *data, int map_x, int map_y)
{
	if (!in_bounds(data, map_x, map_y))
		return (0);
	if (!data->map.grid || !data->map.grid[map_y])
		return (0);
	if (!data->map.grid[map_y][map_x])
		return (0);
	return (data->map.grid[map_y][map_x] == DOOR_CLOSED);
}

// open_door_at
static int	open_door_at(t_data *data, int map_x, int map_y)
{
	int	state;

	if (!is_door_tile(data, map_x, map_y))
		return (0);
	state = door_state(data, map_x, map_y);
	if (state == DOOR_STATE_CLOSED || state == DOOR_STATE_CLOSING)
	{
		set_door_state(data, map_x, map_y, DOOR_STATE_OPENING);
		return (1);
	}
	return (0);
}

// try_open_near_door
static void	try_open_near_door(t_data *data)
{
	int	map_x;
	int	map_y;

	map_x = (int)(data->mlx.player.pos_x + data->mlx.player.dir_x);
	map_y = (int)(data->mlx.player.pos_y + data->mlx.player.dir_y);
	if (open_door_at(data, map_x, map_y))
		return ;
	map_x = (int)data->mlx.player.pos_x;
	map_y = (int)data->mlx.player.pos_y;
	open_door_at(data, map_x, map_y);
}

// handle_door
void	handle_door(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_E))
	{
		if (!data->mlx.player.door_pressed)
		{
			data->mlx.player.door_pressed = 1;
			try_open_near_door(data);
		}
	}
	else
		data->mlx.player.door_pressed = 0;
}
