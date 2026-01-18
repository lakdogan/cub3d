/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:46 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:47 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d.h"
#include "../../../includes/graphical.h"
#include <stdio.h>

// init mlx window
// initializes mlx window
int32_t	init_mlx_window(t_data *data)
{
	data->mlx.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", true);
	if (!data->mlx.mlx)
	{
		printf("%s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}

// init_world_textures
static int	init_world_textures(t_data *data)
{
	if (load_wall_textures(data) == INIT_FAILED)
	{
		cleanup_wall_tex(data);
		cleanup_world_tex(data);
		mlx_delete_image(data->mlx.mlx, data->mlx.world.img);
		mlx_close_window(data->mlx.mlx);
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}

// creates the world image buffer
int	init_mlx_world_image(t_data *data)
{
	data->mlx.world.img = mlx_new_image(data->mlx.mlx, WIDTH, HEIGHT);
	if (!data->mlx.world.img)
	{
		mlx_close_window(data->mlx.mlx);
		printf("World: %s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	if (init_world_textures(data) == INIT_FAILED)
		return (INIT_FAILED);
	if (alloc_wall_ends(data) == INIT_FAILED)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}
