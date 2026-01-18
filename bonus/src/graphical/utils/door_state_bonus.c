/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_state_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:39 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:40 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// door_index
static int	door_index(t_data *data, int map_x, int map_y)
{
	return (map_y * data->map.width + map_x);
}

// door_state
int	door_state(t_data *data, int map_x, int map_y)
{
	int	idx;

	if (!data->map.door_state)
		return (DOOR_STATE_CLOSED);
	if (!in_bounds(data, map_x, map_y))
		return (DOOR_STATE_CLOSED);
	idx = door_index(data, map_x, map_y);
	return (data->map.door_state[idx]);
}

// set_door_state
void	set_door_state(t_data *data, int map_x, int map_y, int state)
{
	int	idx;

	if (!data->map.door_state)
		return ;
	if (!in_bounds(data, map_x, map_y))
		return ;
	idx = door_index(data, map_x, map_y);
	data->map.door_state[idx] = (char)state;
}
