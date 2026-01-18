/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_mlx_floor_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:28 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:13:28 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <stdio.h>

// load_floor_tex
int	load_floor_tex(t_data *data)
{
	if (!data->mlx.floor_xpm_path)
	{
		data->mlx.floor_xpm = NULL;
		return (INIT_SUCCED);
	}
	data->mlx.floor_xpm = mlx_load_xpm42(data->mlx.floor_xpm_path);
	if (!data->mlx.floor_xpm)
		printf("Floor: %s\n", mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}
