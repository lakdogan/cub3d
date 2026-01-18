/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_textures_load_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:10 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:10 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <stdio.h>

// zombie_load_frame
static int	zombie_load_frame(t_data *data, t_zombie_tex_paths *paths, int dir,
		int frame)
{
	data->mlx.zombie_tex[dir][frame] = mlx_load_png(paths->walk[dir][frame]);
	if (!data->mlx.zombie_tex[dir][frame])
		printf("Zombie %d,%d: %s\n", dir, frame, mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

// zombie_load_dead_frame
static int	zombie_load_dead_frame(t_data *data, t_zombie_tex_paths *paths,
		int idx)
{
	data->mlx.zombie_dead_tex[idx] = mlx_load_png(paths->dead[idx]);
	if (!data->mlx.zombie_dead_tex[idx])
		printf("Zombie dead %d: %s\n", idx, mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

// zombie_load_walk_textures
static int	zombie_load_walk_textures(t_data *data, t_zombie_tex_paths *paths)
{
	int	dir;
	int	frame;

	dir = 0;
	while (dir < ZOMBIE_DIRS)
	{
		frame = 0;
		while (frame < ZOMBIE_FRAMES)
		{
			if (zombie_load_frame(data, paths, dir, frame) == INIT_FAILED)
				return (INIT_FAILED);
			frame++;
		}
		dir++;
	}
	return (INIT_SUCCED);
}

// zombie_load_dead_textures
static int	zombie_load_dead_textures(t_data *data, t_zombie_tex_paths *paths)
{
	int	i;

	i = 0;
	while (i < ZOMBIE_DEATH_FRAMES)
	{
		if (zombie_load_dead_frame(data, paths, i) == INIT_FAILED)
			return (INIT_FAILED);
		i++;
	}
	return (INIT_SUCCED);
}

// load_zombie_textures
int	load_zombie_textures(t_data *data)
{
	t_zombie_tex_paths	paths;

	zombie_init_paths(&paths);
	zombie_clear_textures(data);
	if (zombie_load_walk_textures(data, &paths) == INIT_FAILED)
		return (INIT_FAILED);
	if (zombie_load_dead_textures(data, &paths) == INIT_FAILED)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}
