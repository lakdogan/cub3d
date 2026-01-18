/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_depth_bonus.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:34 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:34 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d_bonus.h"
#include "../../../../../includes/graphical_bonus.h"

// ray_store_depth_buffer
void	ray_store_depth_buffer(t_data *data, t_raycol *rc, int x)
{
	double	depth;
	int		i;

	if (!data->mlx.zbuffer)
		return ;
	depth = rc->dist;
	if (depth <= 0.0)
		depth = 1e30;
	i = 0;
	while (i < rc->door_count)
	{
		if (rc->door_dist_list[i] > 0.0 && rc->door_dist_list[i] < depth)
			depth = rc->door_dist_list[i];
		i++;
	}
	data->mlx.zbuffer[x] = depth;
}
