#include "cub3d.h"
#include "graphical.h"

void	calculate_the_image_center_position(t_data *data)
{
	data->mlx.frame.posX = (WIDTH - data->mlx.frame.img->width) / 2;
	data->mlx.frame.posY = (HEIGHT - data->mlx.frame.img->height) / 2;
}

// center image on the window
int32_t	place_image_on_window(t_data *data)
{
	calculate_the_image_center_position(data);
	if (mlx_image_to_window(data->mlx.mlx, data->mlx.frame.img,
			data->mlx.frame.posX, data->mlx.frame.posY) == -1)
	{
		mlx_close_window(data->mlx.mlx);
		printf("%s\n", mlx_strerror(mlx_errno));
		return (0);
	}
	return (1);
}

void	put_pixel(mlx_image_t *img, int x, int y, uint32_t color)
{
	uint32_t	*px;

	if (x < 0 || y < 0 || x >= (int)img->width || y >= (int)img->height)
		return ;
	px = (uint32_t *)img->pixels;
	px[y * (int)img->width + x] = color;
}
