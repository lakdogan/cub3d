/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_world_bg_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:09 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:09 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// get_sky_color
uint32_t	get_sky_color(t_data *data)
{
	return (data->mlx.ceiling_colour);
}

// get_sky_tex_color
uint32_t	get_sky_tex_color(t_data *data, int x, int y)
{
	const uint8_t	*tex;
	int				tx;
	int				ty;
	int				idx;

	tex = data->mlx.sky_xpm->texture.pixels;
	tx = x % (int)data->mlx.sky_xpm->texture.width;
	ty = y % (int)data->mlx.sky_xpm->texture.height;
	idx = (ty * (int)data->mlx.sky_xpm->texture.width + tx) * 4;
	return (ft_pixel(tex[idx], tex[idx + 1], tex[idx + 2], tex[idx + 3]));
}

// fills sky color above the horizon
void	fill_sky(t_data *data, uint32_t *buf, int split)
{
	int			x;
	int			y;
	int			width;
	uint32_t	color;

	width = (int)data->mlx.world.img->width;
	y = 0;
	while (y < split)
	{
		x = 0;
		while (x < width)
		{
			if (data->mlx.sky_xpm)
				color = get_sky_tex_color(data, x, y);
			else
				color = get_sky_color(data);
			buf[y * width + x] = color;
			x++;
		}
		y++;
	}
}

// resets wall end markers for floor drawing
void	reset_wall_ends(t_data *data)
{
	int	x;
	int	width;

	if (!data->mlx.wall_ends)
		return ;
	width = (int)data->mlx.world.img->width;
	x = 0;
	while (x < width)
	{
		data->mlx.wall_ends[x] = -1;
		x++;
	}
}
