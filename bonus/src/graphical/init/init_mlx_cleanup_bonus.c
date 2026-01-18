/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx_cleanup_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:18 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:19 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <stdlib.h>
#include <stdio.h>

void	free_door_buffers(t_data *data);
int		alloc_door_buffers(t_data *data);
int		alloc_zbuffer(t_data *data);

// alloc_failed
static int	alloc_failed(t_data *data)
{
	free_door_buffers(data);
	free(data->mlx.wall_ends);
	data->mlx.wall_ends = NULL;
	cleanup_wall_tex(data);
	cleanup_world_tex(data);
	mlx_delete_image(data->mlx.mlx, data->mlx.world.img);
	mlx_close_window(data->mlx.mlx);
	printf("World: %s\n", mlx_strerror(mlx_errno));
	return (INIT_FAILED);
}

// alloc_wall_ends
int	alloc_wall_ends(t_data *data)
{
	data->mlx.wall_ends = NULL;
	data->mlx.door_hits = NULL;
	data->mlx.door_side = NULL;
	data->mlx.door_map_x = NULL;
	data->mlx.door_map_y = NULL;
	data->mlx.door_dist = NULL;
	data->mlx.zbuffer = NULL;
	data->mlx.wall_ends = malloc(sizeof(int) * WIDTH);
	if (!data->mlx.wall_ends)
		return (alloc_failed(data));
	if (alloc_door_buffers(data) == INIT_FAILED)
		return (alloc_failed(data));
	if (alloc_zbuffer(data) == INIT_FAILED)
		return (alloc_failed(data));
	return (INIT_SUCCED);
}
