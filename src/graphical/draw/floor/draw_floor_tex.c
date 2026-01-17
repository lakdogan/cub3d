/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_tex.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:01 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:01 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

// initializes floor casting values for the current row
static int	set_floor_row(t_data *data, t_floorcast *fc)
{
	double	p;
	double	pos_z;

	p = (double)(fc->y - fc->height / 2);
	if (p == 0.0)
		return (0);
	pos_z = 0.5 * (double)fc->height + data->mlx.player.jump_offset;
	fc->row_dist = pos_z / p;
	fc->step_x = fc->row_dist * (fc->ray_x1 - fc->ray_x0) / (double)fc->width;
	fc->step_y = fc->row_dist * (fc->ray_y1 - fc->ray_y0) / (double)fc->width;
	fc->floor_x = data->mlx.player.pos_x + fc->row_dist * fc->ray_x0;
	fc->floor_y = data->mlx.player.pos_y + fc->row_dist * fc->ray_y0;
	return (1);
}

// draws one floor row using the current floorcast values
static void	draw_floor_row(t_floorcast *fc, uint32_t *buf)
{
	int			x;
	int			width;
	uint32_t	color;

	width = fc->width;
	x = 0;
	while (x < width)
	{
		if (fc->y > fc->wall_ends[x])
		{
			color = floor_tex_color(fc);
			buf[fc->y * width + x] = color;
		}
		fc->floor_x += fc->step_x;
		fc->floor_y += fc->step_y;
		x++;
	}
}

// sets static floorcast values for the frame
static void	init_floorcast(t_data *data, t_floorcast *fc, int split)
{
	fc->width = (int)data->mlx.world.img->width;
	fc->height = (int)data->mlx.world.img->height;
	fc->y = split;
	fc->split = split;
	fc->wall_ends = data->mlx.wall_ends;
	fc->tex = data->mlx.floor_xpm->texture.pixels;
	fc->tex_w = (int)data->mlx.floor_xpm->texture.width;
	fc->tex_h = (int)data->mlx.floor_xpm->texture.height;
	fc->ray_x0 = data->mlx.player.dir_x - data->mlx.player.plane_x;
	fc->ray_y0 = data->mlx.player.dir_y - data->mlx.player.plane_y;
	fc->ray_x1 = data->mlx.player.dir_x + data->mlx.player.plane_x;
	fc->ray_y1 = data->mlx.player.dir_y + data->mlx.player.plane_y;
}

// draws the textured floor using floor casting
void	draw_floor_texture(t_data *data, uint32_t *buf, int split)
{
	t_floorcast	fc;

	if (!data->mlx.floor_xpm)
	{
		draw_floor_fallback(data, buf, split);
		return ;
	}
	init_floorcast(data, &fc, split);
	while (fc.y < fc.height)
	{
		if (set_floor_row(data, &fc))
			draw_floor_row(&fc, buf);
		fc.y++;
	}
}
