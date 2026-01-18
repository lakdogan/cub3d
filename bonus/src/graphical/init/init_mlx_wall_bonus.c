/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx_wall_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:36 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:37 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <stdio.h>

// load_wall_tex
int	load_wall_tex(xpm_t **dst, const char *path, const char *label)
{
	*dst = mlx_load_xpm42(path);
	if (!*dst)
		printf("%s: %s\n", label, mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

// load_wall_textures
int	load_wall_textures(t_data *data)
{
	data->mlx.north_xpm = NULL;
	data->mlx.south_xpm = NULL;
	data->mlx.west_xpm = NULL;
	data->mlx.east_xpm = NULL;
	if (load_wall_tex(&data->mlx.north_xpm,
			data->mlx.north_xpm_path, "North") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.south_xpm,
			data->mlx.south_xpm_path, "South") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.west_xpm,
			data->mlx.west_xpm_path, "West") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.east_xpm,
			data->mlx.east_xpm_path, "East") == INIT_FAILED)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}
