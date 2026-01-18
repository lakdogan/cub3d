/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start_game.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:09:51 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:09:52 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"
#include "../../includes/graphical.h"

// sets up mlx and enters the main loop
int32_t	mlx_start(t_data *data)
{
	if (!init_mlx_window(data) || !init_mlx_world_image(data))
		return (ERROR);
	if (!place_world_on_window(data))
	{
		if (data->mlx.wall_ends)
			free(data->mlx.wall_ends);
		return (ERROR);
	}
	init_player(data);
	mlx_loop_hook(data->mlx.mlx, game_loop, data);
	mlx_loop(data->mlx.mlx);
	mlx_terminate(data->mlx.mlx);
	if (data->mlx.wall_ends)
		free(data->mlx.wall_ends);
	return (EXIT_SUCCESS);
}
