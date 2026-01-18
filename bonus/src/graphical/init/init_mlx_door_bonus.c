/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx_door_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:23 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:24 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <stdio.h>

// load_door_frame
static int	load_door_frame(t_data *data, int idx, const char *path)
{
	data->mlx.door_xpm[idx] = mlx_load_xpm42(path);
	if (!data->mlx.door_xpm[idx])
		printf("Door %d: %s\n", idx, mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

// load_door_textures
int	load_door_textures(t_data *data)
{
	int			i;

	i = 0;
	while (i < DOOR_FRAMES)
	{
		data->mlx.door_xpm[i] = NULL;
		i++;
	}
	if (load_door_frame(data, 0, "textures/door_0.xpm42") == INIT_FAILED)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}
