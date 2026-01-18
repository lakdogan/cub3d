/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_weapon_offsets_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:18 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:18 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// weapon_swing_offset
static int	weapon_swing_offset(t_data *data, int max)
{
	int	frame;
	int	mid;
	int	offset;

	if (!data->mlx.player.swinging)
		return (0);
	frame = data->mlx.player.swing_frame;
	mid = WEAPON_SWING_FRAMES / 2;
	if (mid <= 0)
		return (0);
	if (frame <= mid)
		offset = (max * frame) / mid;
	else
		offset = (max * (WEAPON_SWING_FRAMES - frame)) / mid;
	return (offset);
}

// weapon_scaled_size
static int	weapon_scaled_size(int size)
{
	int	scaled;

	scaled = size * WEAPON_SCALE / 100;
	if (scaled <= 0)
		scaled = 1;
	return (scaled);
}

// weapon_offset_x
static int	weapon_offset_x(t_data *data, int draw_w)
{
	int	world_w;
	int	x;

	world_w = (int)data->mlx.world.img->width;
	x = (world_w - draw_w) / 2 + WEAPON_OFFSET_X;
	x += weapon_swing_offset(data, WEAPON_SWING_MAX_X);
	return (x);
}

// weapon_offset_y
static int	weapon_offset_y(t_data *data, int draw_h)
{
	int	world_h;
	int	y;

	world_h = (int)data->mlx.world.img->height;
	y = world_h - draw_h + WEAPON_OFFSET_Y;
	y += weapon_swing_offset(data, WEAPON_SWING_MAX_Y);
	return (y);
}

// weapon_init_draw
void	weapon_init_draw(t_weapon_draw *wd, t_data *data, mlx_texture_t *tex)
{
	wd->data = data;
	wd->tex = tex;
	wd->draw_w = weapon_scaled_size((int)tex->width);
	wd->draw_h = weapon_scaled_size((int)tex->height);
	wd->off_x = weapon_offset_x(data, wd->draw_w);
	wd->off_y = weapon_offset_y(data, wd->draw_h);
}
