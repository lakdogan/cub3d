/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_world_bg.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:04 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:05 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

// computes the horizon split
int	get_horizon_split(t_data *data)
{
	int	split;
	int	height;

	height = (int)data->mlx.world.img->height;
	split = height / 2;
	if (split < 0)
		return (0);
	if (split > height)
		return (height);
	return (split);
}

// clears the image and redraws the sky
void	clear_world_image(t_data *data)
{
	uint32_t	*buf;
	int			split;

	buf = (uint32_t *)data->mlx.world.img->pixels;
	split = get_horizon_split(data);
	reset_wall_ends(data);
	fill_sky(data, buf, split);
}
