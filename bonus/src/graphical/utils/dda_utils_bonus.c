/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_utils_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:24 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:25 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// checks a map cell for a wall with bounds safety
int	is_wall_at(t_data *data, int map_x, int map_y)
{
	char	c;

	if (!data->map.grid)
		return (1);
	if (map_x < 0 || map_y < 0)
		return (1);
	if (map_y >= data->map.height || map_x >= data->map.width)
		return (1);
	if (!data->map.grid[map_y] || !data->map.grid[map_y][map_x])
		return (1);
	c = data->map.grid[map_y][map_x];
	if (c == '1')
		return (1);
	if (c == DOOR_CLOSED
		&& door_state(data, map_x, map_y) != DOOR_STATE_OPEN)
		return (1);
	return (0);
}

// verifies map coordinates are inside the grid
int	in_bounds(t_data *data, int map_x, int map_y)
{
	if (map_x < 0 || map_y < 0)
		return (0);
	if (map_y >= data->map.height)
		return (0);
	if (map_x >= data->map.width)
		return (0);
	return (1);
}
