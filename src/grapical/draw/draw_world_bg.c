#include "cub3d.h"
#include "graphical.h"

// clears the image and redraws floor and ceiling
void	clear_world_image(t_data *data)
{
	uint32_t	x;
	uint32_t	y;
	uint32_t	*buf;
	uint32_t	color_top;
	uint32_t	color_bottom;

	buf = (uint32_t *)data->mlx.world.img->pixels;
	color_top = ft_pixel(135, 206, 235, 255);
	color_bottom = ft_pixel(255, 255, 255, 255);
	y = 0;
	while (y < data->mlx.world.img->height)
	{
		x = 0;
		while (x < data->mlx.world.img->width)
		{
			if (y < data->mlx.world.img->height / 2)
				buf[y * data->mlx.world.img->width + x] = color_top;
			else
				buf[y * data->mlx.world.img->width + x] = color_bottom;
			x++;
		}
		y++;
	}
}
