/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_buffers_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:14 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:15 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <stdlib.h>

// free_door_buffers
void	free_door_buffers(t_data *data)
{
	free(data->mlx.door_hits);
	free(data->mlx.door_side);
	free(data->mlx.door_map_x);
	free(data->mlx.door_map_y);
	free(data->mlx.door_dist);
	free(data->mlx.zbuffer);
	data->mlx.door_hits = NULL;
	data->mlx.door_side = NULL;
	data->mlx.door_map_x = NULL;
	data->mlx.door_map_y = NULL;
	data->mlx.door_dist = NULL;
	data->mlx.zbuffer = NULL;
}

// alloc_door_buffers
int	alloc_door_buffers(t_data *data)
{
	data->mlx.door_hits = malloc(sizeof(int) * WIDTH);
	if (!data->mlx.door_hits)
		return (INIT_FAILED);
	data->mlx.door_side = malloc(sizeof(int) * WIDTH * DOOR_OVERLAYS);
	if (!data->mlx.door_side)
		return (INIT_FAILED);
	data->mlx.door_map_x = malloc(sizeof(int) * WIDTH * DOOR_OVERLAYS);
	if (!data->mlx.door_map_x)
		return (INIT_FAILED);
	data->mlx.door_map_y = malloc(sizeof(int) * WIDTH * DOOR_OVERLAYS);
	if (!data->mlx.door_map_y)
		return (INIT_FAILED);
	data->mlx.door_dist = malloc(sizeof(double) * WIDTH * DOOR_OVERLAYS);
	if (!data->mlx.door_dist)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}

// alloc_zbuffer
int	alloc_zbuffer(t_data *data)
{
	data->mlx.zbuffer = malloc(sizeof(double) * WIDTH);
	if (!data->mlx.zbuffer)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}
