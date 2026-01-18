/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_game_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:09:51 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:09:52 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"
#include "../../includes/graphical_bonus.h"

// sets up mlx and enters the main loop
int32_t	mlx_start(t_data *data)
{
	if (init_doors(data) == INIT_FAILED)
		return (ERROR);
	if (!init_mlx_window(data) || !init_mlx_minimap_image(data)
		|| !init_mlx_world_image(data))
	{
		free_doors(data);
		return (ERROR);
	}
	if (!place_world_on_window(data) || !place_minimap_on_window(data))
	{
		free_doors(data);
		return (ERROR);
	}
	init_player(data);
	init_zombie(data);
	init_mouse_hooks(data);
	mlx_loop_hook(data->mlx.mlx, game_loop, data);
	mlx_loop(data->mlx.mlx);
	mlx_terminate(data->mlx.mlx);
	free_zombie(data);
	free_doors(data);
	return (EXIT_SUCCESS);
}
