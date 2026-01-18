/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_init_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:47 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:47 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <stdlib.h>

// init_zombie
void	init_zombie(t_data *data)
{
	int	x;
	int	y;

	zombie_reset_all(&data->mlx.zombie);
	if (!zombie_find_spawn(data, &x, &y))
		return ;
	data->mlx.zombie.center_x = (x + 0.5) * BLOCK_SIZE;
	data->mlx.zombie.center_y = (y + 0.5) * BLOCK_SIZE;
	data->mlx.zombie.active = 1;
	zombie_alloc_buffers(data, &data->mlx.zombie);
}

// free_zombie
void	free_zombie(t_data *data)
{
	free(data->mlx.zombie.dist);
	free(data->mlx.zombie.queue);
	data->mlx.zombie.dist = NULL;
	data->mlx.zombie.queue = NULL;
	data->mlx.zombie.dist_size = 0;
	data->mlx.zombie.active = 0;
}
