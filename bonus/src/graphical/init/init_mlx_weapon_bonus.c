/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx_weapon_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:41 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:42 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <stdio.h>

// weapon_paths
static void	weapon_paths(const char **paths)
{
	paths[0] = "textures/weaponidle1.png";
	paths[1] = "textures/weaponidle2.png";
	paths[2] = "textures/weaponidle3.png";
	paths[3] = "textures/weaponidle4.png";
}

// load_weapon_frame
static int	load_weapon_frame(t_data *data, int idx, const char *path)
{
	data->mlx.weapon_tex[idx] = mlx_load_png(path);
	if (!data->mlx.weapon_tex[idx])
		printf("Weapon %d: %s\n", idx, mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

// load_weapon_tex
int	load_weapon_tex(t_data *data)
{
	const char	*paths[WEAPON_FRAMES];
	int			i;

	weapon_paths(paths);
	i = 0;
	while (i < WEAPON_FRAMES)
	{
		data->mlx.weapon_tex[i] = NULL;
		if (load_weapon_frame(data, i, paths[i]) == INIT_FAILED)
			return (INIT_FAILED);
		i++;
	}
	return (INIT_SUCCED);
}
