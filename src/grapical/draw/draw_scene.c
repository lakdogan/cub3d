#include "cub3d.h"
#include "graphical.h"

static void	draw_tile(mlx_image_t *img, int tile_y, int tile_x, uint32_t color)
{
	int	start_x;
	int	start_y;
	int	y;
	int	x;

	start_x = tile_x * BLOCK_SIZE;
	start_y = tile_y * BLOCK_SIZE;
	y = 0;
	while (y < BLOCK_SIZE)
	{
		x = 0;
		while (x < BLOCK_SIZE)
		{
			put_pixel(img, start_x + x, start_y + y, color);
			x++;
		}
		y++;
	}
}

static void	init_player_position(t_data *data, char c, int x, int y)
{
	if ((c == 'N' || c == 'S' || c == 'E' || c == 'W')
		&& !data->mlx.player.already_initialized)
	{
		data->mlx.player.already_initialized = 1;
		data->mlx.player.start_x = x * BLOCK_SIZE;
		data->mlx.player.start_y = y * BLOCK_SIZE;
		data->mlx.player.start_view_direction = c;
	}
}

void	draw_scene(t_data *data)
{
	int			y;
	int			x;
	mlx_image_t	*img;
	char		c;

	img = data->mlx.frame.img;
	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			c = data->map.grid[y][x];
			if (c == '1')
				draw_tile(img, y, x, 0xFF555555);
			else
				draw_tile(img, y, x, 0xFF222222);
			init_player_position(data, c, x, y);
			x++;
		}
		y++;
	}
}
