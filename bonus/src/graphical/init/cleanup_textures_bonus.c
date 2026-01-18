/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_textures_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:10 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:10 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// cleanup_wall_tex
void	cleanup_wall_tex(t_data *data)
{
	if (data->mlx.north_xpm)
		mlx_delete_xpm42(data->mlx.north_xpm);
	if (data->mlx.south_xpm)
		mlx_delete_xpm42(data->mlx.south_xpm);
	if (data->mlx.west_xpm)
		mlx_delete_xpm42(data->mlx.west_xpm);
	if (data->mlx.east_xpm)
		mlx_delete_xpm42(data->mlx.east_xpm);
}

// cleanup_world_tex
void	cleanup_world_tex(t_data *data)
{
	int	i;

	if (data->mlx.floor_xpm)
		mlx_delete_xpm42(data->mlx.floor_xpm);
	if (data->mlx.sky_xpm)
		mlx_delete_xpm42(data->mlx.sky_xpm);
	i = 0;
	while (i < WEAPON_FRAMES)
	{
		if (data->mlx.weapon_tex[i])
			mlx_delete_texture(data->mlx.weapon_tex[i]);
		i++;
	}
	cleanup_zombie_textures(data);
	i = 0;
	while (i < DOOR_FRAMES)
	{
		if (data->mlx.door_xpm[i])
			mlx_delete_xpm42(data->mlx.door_xpm[i]);
		i++;
	}
}
