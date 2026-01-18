/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validations_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:02 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:03 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// checks if a world position hits a wall tile
int	is_wall(t_data *data, double px, double py)
{
	int		map_x;
	int		map_y;
	char	c;

	map_x = (int)(px / (double)BLOCK_SIZE);
	map_y = (int)(py / (double)BLOCK_SIZE);
	if (map_x < 0 || map_y < 0)
		return (1);
	if (!data->map.grid[map_y] || !data->map.grid[map_y][map_x])
		return (1);
	c = data->map.grid[map_y][map_x];
	if (c == '1')
		return (1);
	if (c == DOOR_CLOSED && door_state(data, map_x, map_y) != DOOR_STATE_OPEN)
		return (1);
	return (0);
}
