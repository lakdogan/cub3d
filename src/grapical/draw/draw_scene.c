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
	while (y < BLOCK_SIZE - 1)
	{
		x = 0;
		while (x < BLOCK_SIZE - 1)
		{
			put_pixel(img, start_x + x, start_y + y, color);
			x++;
		}
		y++;
	}
}

void	init_player_dir(t_data *data, char dir)
{
	if (dir == EAST)
		data->mlx.player.angle = 0.0;
	else if (dir == NORTH)
		data->mlx.player.angle = -data->mlx.player.pi / 2;
	else if (dir == WEST)
		data->mlx.player.angle = data->mlx.player.pi;
	else if (dir == SOUTH)
		data->mlx.player.angle = data->mlx.player.pi / 2;
	else
		return ;
	data->mlx.player.dir_x = cos(data->mlx.player.angle);
	data->mlx.player.dir_y = sin(data->mlx.player.angle);
}

static void	init_player_position(t_data *data, char c, int x, int y)
{
	if ((c == 'N' || c == 'S' || c == 'E' || c == 'W')
		&& !data->mlx.player.already_initialized)
	{
		data->mlx.player.already_initialized = 1;
		data->mlx.player.center_x = x * BLOCK_SIZE + BLOCK_SIZE / 2;
		data->mlx.player.center_y = y * BLOCK_SIZE + BLOCK_SIZE / 2;
		data->mlx.player.start_view_direction = c;
		init_player_dir(data, c);
		data->mlx.player.plane_x = -data->mlx.player.dir_y
			* data->mlx.player.field_of_view;
		data->mlx.player.plane_y = data->mlx.player.dir_x
			* data->mlx.player.field_of_view;
		data->mlx.player.pixel_x = (int)data->mlx.player.center_x;
		data->mlx.player.pixel_y = (int)data->mlx.player.center_y;
	}
}

void	draw_scene(t_data *data)
{
	int			y;
	int			x;
	mlx_image_t	*img;
	char		c;

	img = data->mlx.minimap.img;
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
