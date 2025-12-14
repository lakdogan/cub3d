#include "cub3d.h"
#include "graphical.h"

uint32_t	x_map_boundaries_exceeded(t_data *data, int *x, mlx_image_t *img)
{
	if (data->mlx.player.curr_x < 0
		|| (int)data->mlx.player.curr_x >= (int)img->width)
	{
		(*x)++;
		printf("OUT OF MAP !!!!!"); // TODO : MAP COLISION HANDLING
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

void    draw_player_curr_position(t_data *data, mlx_image_t *img)
{
    uint32_t *px = (uint32_t *)img->pixels;
    px[(int)data->mlx.player.curr_y
				* (int)img->width
				+ (int)data->mlx.player.curr_x] = data->mlx.player.color;
}

void	draw_player(void *param)
{
	t_data	*data;
	int	y;
	int	x;
    mlx_image_t *img;

	data = param;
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
			draw_player_curr_position(data, img);
			x++;
		}
		y++;
	}
}
