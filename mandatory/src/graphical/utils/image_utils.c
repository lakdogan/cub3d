/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:53 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:25:44 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d.h"
#include "../../../includes/graphical.h"
#include <stdio.h>

// centers the world image in the window
void	calculate_the_image_center_position(t_data *data)
{
	data->mlx.world.posx = (WIDTH - data->mlx.world.img->width) / 2;
	data->mlx.world.posy = (HEIGHT - data->mlx.world.img->height) / 2;
}

// places the world image on the window
int32_t	place_world_on_window(t_data *data)
{
	calculate_the_image_center_position(data);
	if (mlx_image_to_window(data->mlx.mlx, data->mlx.world.img,
			data->mlx.world.posx, data->mlx.world.posy) == -1)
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
