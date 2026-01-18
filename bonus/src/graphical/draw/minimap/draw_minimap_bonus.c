/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_minimap_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:54 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:55 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// draws one tile on the minimap
static void	draw_tile(t_data *data, int tile_y, int tile_x, uint32_t color)
{
	int			start_x;
	int			start_y;
	int			y;
	int			x;
	mlx_image_t	*img;

	img = data->mlx.minimap.img;
	start_x = tile_x * data->mlx.minimap.tile_size;
	start_y = tile_y * data->mlx.minimap.tile_size;
	y = 0;
	while (y < data->mlx.minimap.tile_size)
	{
		x = 0;
		while (x < data->mlx.minimap.tile_size)
		{
			put_pixel(img, start_x + x, start_y + y, color);
			x++;
		}
		y++;
	}
}

// draws a row of tiles in the minimap view
static void	draw_minimap_row(t_data *data, int y)
{
	int		x;
	char	c;

	x = 0;
	while (x < (int)data->mlx.minimap.img->width / data->mlx.minimap.tile_size)
	{
		if (data->mlx.minimap.view_x + x >= data->map.width)
			break ;
		c = data->map.grid[data->mlx.minimap.view_y
			+ y][data->mlx.minimap.view_x + x];
		if (c == '1')
			draw_tile(data, y, x, 0xFF555555);
		else if (c == DOOR_CLOSED)
			draw_tile(data, y, x, 0xFF7A4A2A);
		else
			draw_tile(data, y, x, 0xFF222222);
		x++;
	}
}

// draws all visible minimap tiles
static void	draw_minimap_tiles(t_data *data)
{
	int	y;

	y = 0;
	while (y < (int)data->mlx.minimap.img->height / data->mlx.minimap.tile_size)
	{
		if (data->mlx.minimap.view_y + y >= data->map.height)
			break ;
		draw_minimap_row(data, y);
		y++;
	}
}

// checks that the map data is valid
static int	map_ready(t_data *data)
{
	if (!data->map.grid)
		return (0);
	if (data->map.width <= 0 || data->map.height <= 0)
		return (0);
	return (1);
}

// renders the minimap
void	draw_minimap(t_data *data)
{
	if (!map_ready(data))
		return ;
	init_player_if_needed(data);
	update_minimap_view(data);
	draw_minimap_tiles(data);
}
