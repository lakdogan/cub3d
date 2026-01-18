/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_player_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:50 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:51 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <math.h>

// draws one player pixel if inside the minimap image
void	print_player_pixel(t_data *data, mlx_image_t *img)
{
	if (data->mlx.player.pixel_x >= 0
		&& data->mlx.player.pixel_x < (int)img->width
		&& data->mlx.player.pixel_y >= 0
		&& data->mlx.player.pixel_y < (int)img->height)
	{
		put_pixel(img, data->mlx.player.pixel_x, data->mlx.player.pixel_y,
			data->mlx.player.color);
	}
}

// draws a filled circle for the player marker
static void	draw_player_circle(t_data *data, int base_x, int base_y, int radius)
{
	int	x;
	int	y;

	y = -radius;
	while (y <= radius)
	{
		x = -radius;
		while (x <= radius)
		{
			if (x * x + y * y <= radius * radius)
			{
				data->mlx.player.pixel_x = base_x + x;
				data->mlx.player.pixel_y = base_y + y;
				print_player_pixel(data, data->mlx.minimap.img);
			}
			x++;
		}
		y++;
	}
}

// draws a filled fov slice for direction
static void	draw_player_fov(t_data *data, int base_x, int base_y, int radius)
{
	int		x;
	int		y;
	double	cos_limit;
	double	dot;

	cos_limit = cos(atan(data->mlx.player.field_of_view));
	cos_limit *= cos_limit;
	y = -radius;
	while (y <= radius)
	{
		x = -radius;
		while (x <= radius)
		{
			if (x * x + y * y <= radius * radius)
			{
				dot = data->mlx.player.dir_x * (double)x
					+ data->mlx.player.dir_y * (double)y;
				if (dot > 0.0 && dot * dot >= (x * x + y * y) * cos_limit)
					put_pixel(data->mlx.minimap.img, base_x + x, base_y + y,
						data->mlx.player.marker_color);
			}
			x++;
		}
		y++;
	}
}

// draws the player and direction indicator on minimap
void	draw_player(t_data *data)
{
	double	pos_x;
	double	pos_y;
	int		base_x;
	int		base_y;
	int		radius;

	pos_x = data->mlx.player.center_x / (double)BLOCK_SIZE;
	pos_y = data->mlx.player.center_y / (double)BLOCK_SIZE;
	base_x = (int)((pos_x - data->mlx.minimap.view_x)
			* data->mlx.minimap.tile_size);
	base_y = (int)((pos_y - data->mlx.minimap.view_y)
			* data->mlx.minimap.tile_size);
	radius = (int)(data->mlx.player.radius * data->mlx.minimap.tile_size
			/ BLOCK_SIZE);
	draw_player_circle(data, base_x, base_y, radius);
	radius = data->mlx.minimap.tile_size / 4;
	draw_player_fov(data, base_x, base_y, radius);
}
