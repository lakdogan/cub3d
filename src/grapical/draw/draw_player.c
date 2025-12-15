#include "cub3d.h"
#include "graphical.h"

// TODO : MAP COLISION HANDLING
uint32_t	x_map_boundaries_exceeded(t_data *data, int *x, mlx_image_t *img)
{
	if (data->mlx.player.curr_x < 0
		|| (int)data->mlx.player.curr_x >= (int)img->width)
	{
		(*x)++;
		printf("OUT OF MAP !!!!!");
		return (1);
	}
	return (0);
}

uint32_t	y_map_boundaries_exceeded(t_data *data, int *x, mlx_image_t *img)
{
	if (data->mlx.player.curr_y < 0
		|| data->mlx.player.curr_y >= (int)img->height)
	{
		(*x)++;
		printf("TURN BAAAAACK!!!");
		return (1);
	}
	return (0);
}

void	draw_player(t_data *data)
{
	int			y;
	int			x;
	mlx_image_t	*img;

	img = data->mlx.frame.img;
	y = 0;
	while (y < data->mlx.player.size)
	{
		x = 0;
		while (x < data->mlx.player.size)
		{
			data->mlx.player.curr_x = (int)data->mlx.player.start_x + x;
			data->mlx.player.curr_y = (int)data->mlx.player.start_y + y;
			if (x_map_boundaries_exceeded(data, &x, img))
				continue ;
			if (y_map_boundaries_exceeded(data, &x, img))
				continue ;
			put_pixel(img, (int)data->mlx.player.curr_x,
				(int)data->mlx.player.curr_y, data->mlx.player.color);
			x++;
		}
		y++;
	}
}
