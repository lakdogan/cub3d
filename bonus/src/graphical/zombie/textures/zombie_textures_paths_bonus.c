/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_textures_paths_bonus.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:14 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:14 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_fill_walk_base
static void	zombie_fill_walk_base(t_zombie_tex_paths *paths)
{
	paths->walk[0][0] = "textures/zombie/ZOMBA1.png";
	paths->walk[0][1] = "textures/zombie/ZOMBB1.png";
	paths->walk[0][2] = "textures/zombie/ZOMBC1.png";
	paths->walk[0][3] = "textures/zombie/ZOMBD1.png";
	paths->walk[0][4] = "textures/zombie/ZOMBE1.png";
	paths->walk[0][5] = "textures/zombie/ZOMBF1.png";
	paths->walk[0][6] = "textures/zombie/ZOMBG1.png";
	paths->walk[0][7] = "textures/zombie/ZOMBH1.png";
}

// zombie_copy_walk_paths
static void	zombie_copy_walk_paths(t_zombie_tex_paths *paths)
{
	int	dir;
	int	frame;

	dir = 1;
	while (dir < ZOMBIE_DIRS)
	{
		frame = 0;
		while (frame < ZOMBIE_FRAMES)
		{
			paths->walk[dir][frame] = paths->walk[0][frame];
			frame++;
		}
		dir++;
	}
}

// zombie_fill_dead_paths
static void	zombie_fill_dead_paths(t_zombie_tex_paths *paths)
{
	paths->dead[0] = "textures/zombie/dead/ZOMBI0.png";
	paths->dead[1] = "textures/zombie/dead/ZOMBJ0.png";
	paths->dead[2] = "textures/zombie/dead/ZOMBK0.png";
	paths->dead[3] = "textures/zombie/dead/ZOMBL0.png";
	paths->dead[4] = "textures/zombie/dead/ZOMBM0.png";
}

// zombie_init_paths
void	zombie_init_paths(t_zombie_tex_paths *paths)
{
	zombie_fill_walk_base(paths);
	zombie_copy_walk_paths(paths);
	zombie_fill_dead_paths(paths);
}
