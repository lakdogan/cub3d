#include "cub3d.h"
#include "graphical.h"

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

static void	draw_player_pixel_offset(t_data *data, int offset_x, int offset_y)
{
	double	pos_x;
	double	pos_y;

	pos_x = data->mlx.player.center_x / (double)BLOCK_SIZE;
	pos_y = data->mlx.player.center_y / (double)BLOCK_SIZE;
	data->mlx.player.pixel_x = (int)((pos_x - data->mlx.minimap.view_x)
			* data->mlx.minimap.tile_size) + offset_x;
	data->mlx.player.pixel_y = (int)((pos_y - data->mlx.minimap.view_y)
			* data->mlx.minimap.tile_size) + offset_y;
	print_player_pixel(data, data->mlx.minimap.img);
}

static void	draw_player_circle(t_data *data, int radius)
{
	int	offset_y;
	int	offset_x;

	offset_y = -radius;
	while (offset_y <= radius)
	{
		offset_x = -radius;
		while (offset_x <= radius)
		{
			if (offset_x * offset_x + offset_y
				* offset_y <= radius * radius)
				draw_player_pixel_offset(data, offset_x, offset_y);
			offset_x++;
		}
		offset_y++;
	}
}

void	draw_player(t_data *data)
{
	int	radius;

	radius = (int)(data->mlx.player.radius
			* data->mlx.minimap.tile_size / BLOCK_SIZE);
	draw_player_circle(data, radius);
}
