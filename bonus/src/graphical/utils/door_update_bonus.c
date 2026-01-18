/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_update_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:44 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:45 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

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

// player_far_from_door
static int	player_far_from_door(t_data *data, int map_x, int map_y)
{
	int	dx;
	int	dy;

	dx = (int)data->mlx.player.pos_x - map_x;
	dy = (int)data->mlx.player.pos_y - map_y;
	if (dx * dx + dy * dy >= 4)
		return (1);
	return (0);
}

// zombie_far_from_door
static int	zombie_far_from_door(t_data *data, int map_x, int map_y)
{
	int	dx;
	int	dy;
	int	zx;
	int	zy;

	if (!data->mlx.zombie.active)
		return (1);
	zx = (int)(data->mlx.zombie.center_x / (double)BLOCK_SIZE);
	zy = (int)(data->mlx.zombie.center_y / (double)BLOCK_SIZE);
	dx = zx - map_x;
	dy = zy - map_y;
	if (dx * dx + dy * dy >= 4)
		return (1);
	return (0);
}

// update_door_cell
static void	update_door_cell(t_data *data, int map_x, int map_y)
{
	int		state;
	double	offset;

	state = door_state(data, map_x, map_y);
	if (state == DOOR_STATE_OPEN
		&& player_far_from_door(data, map_x, map_y)
		&& zombie_far_from_door(data, map_x, map_y))
		state = DOOR_STATE_CLOSING;
	if (state != DOOR_STATE_OPENING && state != DOOR_STATE_CLOSING)
		return ;
	offset = door_offset(data, map_x, map_y);
	if (state == DOOR_STATE_OPENING)
		offset += DOOR_SPEED;
	else
		offset -= DOOR_SPEED;
	if (offset >= 1.0)
		state = DOOR_STATE_OPEN;
	if (offset <= 0.0)
		state = DOOR_STATE_CLOSED;
	set_door_offset(data, map_x, map_y, offset);
	set_door_state(data, map_x, map_y, state);
}

// update_doors
void	update_doors(t_data *data)
{
	int	y;
	int	x;

	if (!data->map.grid || !data->map.door_state)
		return ;
	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			if (is_door_tile(data, x, y))
				update_door_cell(data, x, y);
			x++;
		}
		y++;
	}
}
