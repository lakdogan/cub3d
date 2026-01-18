/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_view_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:40 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:21:50 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// sets full map view scaled to minimap size
static void	set_full_minimap_view(t_data *data)
{
	int	tile_w;
	int	tile_h;
	int	tile_size;

	tile_w = (int)data->mlx.minimap.img->width / data->map.width;
	tile_h = (int)data->mlx.minimap.img->height / data->map.height;
	tile_size = tile_w;
	if (tile_h < tile_size)
		tile_size = tile_h;
	if (tile_size < 1)
		tile_size = 1;
	data->mlx.minimap.tile_size = tile_size;
	data->mlx.minimap.view_x = 0;
	data->mlx.minimap.view_y = 0;
}

// clamps view offset to valid range
static int	clamp_view(int value, int max)
{
	if (max < 0)
		return (0);
	if (value < 0)
		return (0);
	if (value > max)
		return (max);
	return (value);
}

// centers a cropped view around the player
static void	set_cropped_minimap_view(t_data *data)
{
	int	tile_size;
	int	view_w_tiles;
	int	view_h_tiles;
	int	view_x;
	int	view_y;

	tile_size = BLOCK_SIZE / MINIMAP_SCALE;
	if (tile_size < 1)
		tile_size = 1;
	view_w_tiles = (int)data->mlx.minimap.img->width / tile_size;
	view_h_tiles = (int)data->mlx.minimap.img->height / tile_size;
	view_x = data->mlx.player.map_x - view_w_tiles / 2;
	view_y = data->mlx.player.map_y - view_h_tiles / 2;
	view_x = clamp_view(view_x, data->map.width - view_w_tiles);
	view_y = clamp_view(view_y, data->map.height - view_h_tiles);
	data->mlx.minimap.tile_size = tile_size;
	data->mlx.minimap.view_x = view_x;
	data->mlx.minimap.view_y = view_y;
}

// updates minimap view based on input
void	update_minimap_view(t_data *data)
{
	if (!data->mlx.player.already_initialized || mlx_is_key_down(data->mlx.mlx,
			MLX_KEY_TAB))
		set_full_minimap_view(data);
	else
		set_cropped_minimap_view(data);
}
