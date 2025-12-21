#include "cub3d.h"
#include "graphical.h"

// TODO : MAP COLISION HANDLING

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

void	draw_player(t_data *data)
{
	int			offset_y;
	int			offset_x;
	mlx_image_t	*img;

	img = data->mlx.frame.img;
	offset_y = -data->mlx.player.radius;
	while (offset_y <= data->mlx.player.radius)
	{
		offset_x = -data->mlx.player.radius;
		while (offset_x <= data->mlx.player.radius)
		{
			if (offset_x * offset_x + offset_y
				* offset_y <= data->mlx.player.radius * data->mlx.player.radius)
			{
				data->mlx.player.pixel_x = (int)data->mlx.player.center_x
					+ offset_x;
				data->mlx.player.pixel_y = (int)data->mlx.player.center_y
					+ offset_y;
				print_player_pixel(data, img);
			}
			offset_x++;
		}
		offset_y++;
	}
}
