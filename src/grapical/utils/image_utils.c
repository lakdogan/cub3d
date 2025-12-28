#include "cub3d.h"
#include "graphical.h"
#include <stdio.h>

void	calculate_the_image_center_position(t_data *data)
{
	data->mlx.minimap.posX = (WIDTH - data->mlx.minimap.img->width) / 2;
	data->mlx.minimap.posY = (HEIGHT - data->mlx.minimap.img->height) / 2;
}

static void	calc_minimap_top_right(t_data *data)
{
	int32_t	padding;
	int32_t	minimap_width;

	padding = 20;
	minimap_width = (int32_t)(data->map.width * BLOCK_SIZE);
	data->mlx.minimap.posX = (int32_t)WIDTH - minimap_width - padding;
	data->mlx.minimap.posY = padding;
	if (data->mlx.minimap.posX < 0)
		data->mlx.minimap.posX = 0;
	if (data->mlx.minimap.posY < 0)
		data->mlx.minimap.posY = 0;
}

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

void	put_pixel(mlx_image_t *img, int x, int y, uint32_t color)
{
	uint32_t	*px;

	if (x < 0 || y < 0 || x >= (int)img->width || y >= (int)img->height)
		return ;
	px = (uint32_t *)img->pixels;
	px[y * (int)img->width + x] = color;
}
