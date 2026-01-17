/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_fallback.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:09 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:10 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

// get_floor_color
static uint32_t	get_floor_color(t_data *data)
{
	return (data->mlx.floor_colour);
}

// draws a solid floor when texture is missing
void	draw_floor_fallback(t_data *data, uint32_t *buf, int split)
{
	int			x;
	int			y;
	int			width;
	int			*wall_ends;
	uint32_t	color;

	wall_ends = data->mlx.wall_ends;
	if (!wall_ends)
		return ;
	width = (int)data->mlx.world.img->width;
	color = get_floor_color(data);
	y = split;
	while (y < (int)data->mlx.world.img->height)
	{
		x = 0;
		while (x < width)
		{
			if (y > wall_ends[x])
				buf[y * width + x] = color;
			x++;
		}
		y++;
	}
}
