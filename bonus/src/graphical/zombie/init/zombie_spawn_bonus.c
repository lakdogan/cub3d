/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_spawn_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:56 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:56 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_find_spawn
int	zombie_find_spawn(t_data *data, int *out_x, int *out_y)
{
	int	y;
	int	x;

	if (!data->map.grid)
		return (0);
	y = 0;
	while (y < data->map.height)
	{
		if (!data->map.grid[y])
			break ;
		x = 0;
		while (x < data->map.width && data->map.grid[y][x])
		{
			if (data->map.grid[y][x] == 'Z')
			{
				*out_x = x;
				*out_y = y;
				return (1);
			}
			x++;
		}
		y++;
	}
	return (0);
}
