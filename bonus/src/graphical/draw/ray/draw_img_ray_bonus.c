/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_img_ray_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:34 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:35 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// updates player position in the map grid for dda
static void	update_player_pos(t_data *data)
{
	data->mlx.player.pos_x = data->mlx.player.center_x / (double)BLOCK_SIZE;
	data->mlx.player.pos_y = data->mlx.player.center_y / (double)BLOCK_SIZE;
	data->mlx.player.map_x = (int)data->mlx.player.pos_x;
	data->mlx.player.map_y = (int)data->mlx.player.pos_y;
}

// renders the raycasted world image
void	draw_img_ray(t_data *data)
{
	mlx_image_t	*img;
	int			x;
	int			split;
	uint32_t	*buf;

	if (!data->mlx.player.already_initialized)
		init_player_if_needed(data);
	if (!data->mlx.player.already_initialized)
		return ;
	update_player_pos(data);
	img = data->mlx.world.img;
	clear_world_image(data);
	x = 0;
	while (x < (int)img->width)
	{
		draw_column_at(data, img, x);
		x++;
	}
	split = get_horizon_split(data);
	buf = (uint32_t *)img->pixels;
	draw_floor_texture(data, buf, split);
	draw_door_overlay(data);
}
