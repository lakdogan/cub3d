/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_textures_clear_bonus.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:05 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:06 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_clear_walk_textures
static void	zombie_clear_walk_textures(t_data *data)
{
	int	dir;
	int	frame;

	dir = 0;
	while (dir < ZOMBIE_DIRS)
	{
		frame = 0;
		while (frame < ZOMBIE_FRAMES)
		{
			data->mlx.zombie_tex[dir][frame] = NULL;
			frame++;
		}
		dir++;
	}
}

// zombie_clear_dead_textures
static void	zombie_clear_dead_textures(t_data *data)
{
	int	i;

	i = 0;
	while (i < ZOMBIE_DEATH_FRAMES)
	{
		data->mlx.zombie_dead_tex[i] = NULL;
		i++;
	}
}

// zombie_clear_textures
void	zombie_clear_textures(t_data *data)
{
	zombie_clear_walk_textures(data);
	zombie_clear_dead_textures(data);
}
