/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup_textures.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:10 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:10 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d.h"
#include "../../../includes/graphical.h"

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
	(void)data;
}
