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

// sets the world image to full black; TODO: add different floor & ceeling colors
static void	clear_world_image(t_data *data)
{
	uint32_t	i;
	uint32_t	*buf;
	uint32_t	color;

	color = ft_pixel(0, 0, 0, 255);
	buf = (uint32_t *)data->mlx.world.img->pixels;
	i = 0;
	while (i < data->mlx.world.img->width * data->mlx.world.img->height)
		buf[i++] = color;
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

// simple wall shades
static uint32_t	get_wall_color(int side)
{
	if (side == 1)
		return (0xFF666666);
	return (0xFF999999);
}

// generates the wall to draw by the distance between player and the wall
static void	draw_ray_column(mlx_image_t *img, double dist, int side, int x)
{
	int			line_height;
	int			start;
	int			end;
	uint32_t	color;

	if (dist <= 0.0)
		return ;
	line_height = (int)(HEIGHT / dist);
	start = -line_height / 2 + HEIGHT / 2;
	end = line_height / 2 + HEIGHT / 2;
	if (start < 0)
		start = 0;
	if (end >= HEIGHT)
		end = HEIGHT - 1;
	color = get_wall_color(side);
	draw_vertical_line(img, x, start, end, color);
}

// casts the ray for one column; gets the distance between player and the wall; 
// gets the side information of the wall
static void	draw_column_at(t_data *data, mlx_image_t *img, int x)
{
	double	camera_x;
	double	ray_dir_x;
	double	ray_dir_y;
	double	dist;
	int		side;

	camera_x = 2.0 * x / (double)img->width - 1.0;
	ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x * camera_x;
	ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y * camera_x;
	side = 0;
	dist = cast_ray_dda(data, ray_dir_x, ray_dir_y, &side);
	draw_ray_column(img, dist, side, x);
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
