/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:53 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:54 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "graphical.h"
#include <stdio.h>

// centers the minimap image in the window
void	calculate_the_image_center_position(t_data *data)
{
	data->mlx.minimap.posX = (WIDTH - data->mlx.minimap.img->width) / 2;
	data->mlx.minimap.posY = (HEIGHT - data->mlx.minimap.img->height) / 2;
}

// computes the minimap position at the top right
static void	calc_minimap_top_right(t_data *data)
{
	int32_t	padding;
	int32_t	minimap_width;

	padding = 20;
	minimap_width = (int32_t)data->mlx.minimap.img->width;
	data->mlx.minimap.posX = (int32_t)WIDTH - minimap_width - padding;
	data->mlx.minimap.posY = padding;
	if (data->mlx.minimap.posX < 0)
		data->mlx.minimap.posX = 0;
	if (data->mlx.minimap.posY < 0)
		data->mlx.minimap.posY = 0;
}

// places the minimap image on the window
int32_t	place_minimap_on_window(t_data *data)
{
	calc_minimap_top_right(data);
	if (mlx_image_to_window(data->mlx.mlx, data->mlx.minimap.img,
			data->mlx.minimap.posX, data->mlx.minimap.posY) == -1)
	{
		mlx_close_window(data->mlx.mlx);
		printf("Minimap: %s\n", mlx_strerror(mlx_errno));
		return (0);
	}
	return (1);
}

// places the world image on the window
int32_t	place_world_on_window(t_data *data)
{
	calculate_the_image_center_position(data);
	if (mlx_image_to_window(data->mlx.mlx, data->mlx.world.img,
			data->mlx.world.posX, data->mlx.world.posY) == -1)
	{
		mlx_close_window(data->mlx.mlx);
		printf("World: %s\n", mlx_strerror(mlx_errno));
		return (0);
	}
	return (1);
}

// writes a pixel with bounds checking
void	put_pixel(mlx_image_t *img, int x, int y, uint32_t color)
{
	uint32_t	*px;

	if (x < 0 || y < 0 || x >= (int)img->width || y >= (int)img->height)
		return ;
	px = (uint32_t *)img->pixels;
	px[y * (int)img->width + x] = color;
}
