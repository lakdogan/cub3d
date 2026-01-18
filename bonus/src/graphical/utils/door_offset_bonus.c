/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_offset_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:33 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:34 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// door_index
static int	door_index(t_data *data, int map_x, int map_y)
{
	return (map_y * data->map.width + map_x);
}

// door_offset
double	door_offset(t_data *data, int map_x, int map_y)
{
	int	idx;

	if (!data->map.door_offset)
		return (0.0);
	if (!in_bounds(data, map_x, map_y))
		return (0.0);
	idx = door_index(data, map_x, map_y);
	return (data->map.door_offset[idx]);
}

// set_door_offset
void	set_door_offset(t_data *data, int map_x, int map_y, double offset)
{
	int	idx;

	if (!data->map.door_offset)
		return ;
	if (!in_bounds(data, map_x, map_y))
		return ;
	if (offset < 0.0)
		offset = 0.0;
	if (offset > 1.0)
		offset = 1.0;
	idx = door_index(data, map_x, map_y);
	data->map.door_offset[idx] = offset;
}
