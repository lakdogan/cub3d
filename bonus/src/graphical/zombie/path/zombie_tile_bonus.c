/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_tile_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:31 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:31 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_tile_walkable
int	zombie_tile_walkable(t_data *data, int map_x, int map_y)
{
	char	c;

	if (map_x < 0 || map_y < 0)
		return (0);
	if (map_y >= data->map.height || map_x >= data->map.width)
		return (0);
	if (!data->map.grid || !data->map.grid[map_y])
		return (0);
	if (!data->map.grid[map_y][map_x])
		return (0);
	c = data->map.grid[map_y][map_x];
	if (c == '1')
		return (0);
	if (c == DOOR_CLOSED
		&& door_state(data, map_x, map_y) != DOOR_STATE_OPEN)
		return (0);
	return (1);
}
