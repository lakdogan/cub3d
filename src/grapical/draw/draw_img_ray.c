#include "cub3d.h"
#include "graphical.h"

// updates player position in the map.grid and preserves the updated information for dda
static void	update_player_pos(t_data *data)
{
	data->mlx.player.pos_x = data->mlx.player.center_x / (double)BLOCK_SIZE;
	data->mlx.player.pos_y = data->mlx.player.center_y / (double)BLOCK_SIZE;
	data->mlx.player.map_x = (int)data->mlx.player.pos_x;
	data->mlx.player.map_y = (int)data->mlx.player.pos_y;
}

// clears the image and redraws floor and ceeling
static void	clear_world_image(t_data *data)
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

// draws a vertical line of the image (helper for drawing)
static void	draw_vertical_line(mlx_image_t *img, int x, int start, int end,
		uint32_t color)
{
	int	y;

	y = start;
	while (y <= end)
	{
		put_pixel(img, x, y, color);
		y++;
	}
}

// returns color code for NSWE walls.
static uint32_t	get_wall_color(int side, double ray_dir_x, double ray_dir_y)
{
	if (side == 0 && ray_dir_x < 0.0)
		return (0xFF00FF00);
	if (side == 0 && ray_dir_x > 0.0)
		return (0xFFFF0000);
	if (ray_dir_y < 0.0)
		return (0xFF800080);
	return (0xFFFFFF00);
}

// generates the wall to draw by the distance between player and the wall
static void	draw_ray_column(mlx_image_t *img, double dist, int x,
		uint32_t color)
{
	double	line_height;
	int		start;
	int		end;

	if (dist <= 0.0)
		return ;
	line_height = (double)HEIGHT / dist;
	start = (int)(-line_height / 2.0 + (double)HEIGHT / 2.0 + 0.5);
	end = (int)(line_height / 2.0 + (double)HEIGHT / 2.0);
	if (start < 0)
		start = 0;
	if (end >= HEIGHT)
		end = HEIGHT - 1;
	draw_vertical_line(img, x, start, end, color);
}

// casts the ray for one column; gets the distance between player and the wall;
// gets the side information of the wall
static void	draw_column_at(t_data *data, mlx_image_t *img, int x)
{
	double		camera_x;
	double		ray_dir_x;
	double		ray_dir_y;
	double		dist;
	int			side;
	uint32_t	color;

	camera_x = 2.0 * x / (double)img->width - 1.0;
	ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x * camera_x;
	ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y * camera_x;
	side = 0;
	dist = cast_ray_dda(data, ray_dir_x, ray_dir_y, &side);
	color = get_wall_color(side, ray_dir_x, ray_dir_y);
	draw_ray_column(img, dist, x, color);
}

// main entry to create the raycasted img frame
void	draw_img_ray(t_data *data)
{
	mlx_image_t	*img;
	int			x;

	update_player_pos(data);
	img = data->mlx.world.img;
	clear_world_image(data);
	x = 0;
	while (x < (int)img->width)
	{
		draw_column_at(data, img, x);
		x++;
	}
}
