/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_img_ray.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:34 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:35 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

// updates player position for dda
static void	update_player_pos(t_data *data)
{
	data->mlx.player.pos_x = data->mlx.player.center_x / (double)BLOCK_SIZE;
	data->mlx.player.pos_y = data->mlx.player.center_y / (double)BLOCK_SIZE;
}

// renders the raycasted world image
void	draw_img_ray(t_data *data)
{
	mlx_image_t	*img;
	int			x;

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
}
