/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_doors_bonus.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:29 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:29 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d_bonus.h"
#include "../../../../../includes/graphical_bonus.h"

// ray_door_idx
static int	ray_door_idx(int x, int i)
{
	return (x * DOOR_OVERLAYS + i);
}

// ray_store_door_hits
void	ray_store_door_hits(t_data *data, t_raycol *rc, int x)
{
	int	i;
	int	idx;

	if (!data->mlx.door_hits)
		return ;
	data->mlx.door_hits[x] = rc->door_count;
	i = 0;
	while (i < rc->door_count)
	{
		idx = ray_door_idx(x, i);
		data->mlx.door_dist[idx] = rc->door_dist_list[i];
		data->mlx.door_side[idx] = rc->door_side_list[i];
		data->mlx.door_map_x[idx] = rc->door_map_x_list[i];
		data->mlx.door_map_y[idx] = rc->door_map_y_list[i];
		i++;
	}
}
