#include "cub3d.h"
#include "graphical.h"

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
	while (y < data->mlx.minimap.tile_size - 1)
	{
		x = 0;
		while (x < data->mlx.minimap.tile_size - 1)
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

static void	init_player_if_needed(t_data *data)
{
	int		y;
	int		x;
	char	c;

	if (data->mlx.player.already_initialized)
		return ;
	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			c = data->map.grid[y][x];
			init_player_position(data, c, x, y);
			if (data->mlx.player.already_initialized)
				return ;
			x++;
		}
		y++;
	}
}

static void	set_full_minimap_view(t_data *data)
{
	int	tile_w;
	int	tile_h;
	int	tile_size;

	tile_w = (int)data->mlx.minimap.img->width / data->map.width;
	tile_h = (int)data->mlx.minimap.img->height / data->map.height;
	tile_size = tile_w;
	if (tile_h < tile_size)
		tile_size = tile_h;
	if (tile_size < 1)
		tile_size = 1;
	data->mlx.minimap.tile_size = tile_size;
	data->mlx.minimap.view_x = 0;
	data->mlx.minimap.view_y = 0;
}

static int	map_ready(t_data *data)
{
	if (!data->map.grid)
		return (0);
	if (data->map.width <= 0 || data->map.height <= 0)
		return (0);
	return (1);
}

static int	clamp_view(int value, int max)
{
	if (max < 0)
		return (0);
	if (value < 0)
		return (0);
	if (value > max)
		return (max);
	return (value);
}

static void	set_cropped_minimap_view(t_data *data)
{
	int	tile_size;
	int	view_w_tiles;
	int	view_h_tiles;
	int	view_x;
	int	view_y;

	tile_size = MINIMAP_BLOCK_SIZE;
	view_w_tiles = (int)data->mlx.minimap.img->width / tile_size;
	view_h_tiles = (int)data->mlx.minimap.img->height / tile_size;
	view_x = data->mlx.player.map_x - view_w_tiles / 2;
	view_y = data->mlx.player.map_y - view_h_tiles / 2;
	view_x = clamp_view(view_x, data->map.width - view_w_tiles);
	view_y = clamp_view(view_y, data->map.height - view_h_tiles);
	data->mlx.minimap.tile_size = tile_size;
	data->mlx.minimap.view_x = view_x;
	data->mlx.minimap.view_y = view_y;
}

static void	update_minimap_view(t_data *data)
{
	if (!data->mlx.player.already_initialized || mlx_is_key_down(data->mlx.mlx,
			MLX_KEY_TAB))
		set_full_minimap_view(data);
	else
		set_cropped_minimap_view(data);
}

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
		else
			draw_tile(data, y, x, 0xFF222222);
		x++;
	}
}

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

void	draw_scene(t_data *data)
{
	if (!map_ready(data))
		return ;
	init_player_if_needed(data);
	update_minimap_view(data);
	draw_minimap_tiles(data);
}
