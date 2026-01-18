/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_textures_cleanup_bonus.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:00 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:01 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_cleanup_walk
static void	zombie_cleanup_walk(t_data *data)
{
	int	dir;
	int	frame;

	dir = 0;
	while (dir < ZOMBIE_DIRS)
	{
		frame = 0;
		while (frame < ZOMBIE_FRAMES)
		{
			if (data->mlx.zombie_tex[dir][frame])
				mlx_delete_texture(data->mlx.zombie_tex[dir][frame]);
			frame++;
		}
		dir++;
	}
}

// zombie_cleanup_dead
static void	zombie_cleanup_dead(t_data *data)
{
	int	i;

	i = 0;
	while (i < ZOMBIE_DEATH_FRAMES)
	{
		if (data->mlx.zombie_dead_tex[i])
			mlx_delete_texture(data->mlx.zombie_dead_tex[i]);
		i++;
	}
}

// cleanup_zombie_textures
void	cleanup_zombie_textures(t_data *data)
{
	zombie_cleanup_walk(data);
	zombie_cleanup_dead(data);
}
