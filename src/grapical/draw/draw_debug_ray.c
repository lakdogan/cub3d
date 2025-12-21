#include "cub3d.h"
#include "graphical.h"

void	draw_all_rays(t_data *data, mlx_image_t *img);

void	draw_first_ray(t_data *data)
{
	mlx_image_t	*img;

	img = data->mlx.frame.img;
	draw_all_rays(data, img);
}

void	get_tile_pos(t_data *data)
{
	data->mlx.player.pos_x = data->mlx.player.center_x / (double)BLOCK_SIZE;
	data->mlx.player.pos_y = data->mlx.player.center_y / (double)BLOCK_SIZE;
	data->mlx.player.map_x = (int)data->mlx.player.pos_x;
	data->mlx.player.map_y = (int)data->mlx.player.pos_y;
}

void	draw_all_rays(t_data *data, mlx_image_t *img)
{
	int		x;
	double	camera_x;
	double	ray_dir_x;
	double	ray_dir_y;
	double	dist;
	int		skip;
		double hit_x;
		double hit_y;
		int start_px;
		int start_py;
		int end_px;
		int end_py;
		t_line l;
		uint32_t col;

	skip = 1;
	get_tile_pos(data);
	x = 0;
	while (x < (int)img->width)
	{
		camera_x = 2.0 * x / (double)img->width - 1.0;
		ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x
			* camera_x;
		ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y
			* camera_x;
		dist = cast_ray_dda(data, ray_dir_x, ray_dir_y);
		// for debug
		col = ft_pixel(255, 255, 0, 255); // debug
		if (dist > 0.0)
		{
			hit_x = data->mlx.player.pos_x + ray_dir_x * dist;
			hit_y = data->mlx.player.pos_y + ray_dir_y * dist;
			start_px = (int)(data->mlx.player.pos_x * BLOCK_SIZE);
			start_py = (int)(data->mlx.player.pos_y * BLOCK_SIZE);
			end_px = (int)(hit_x * BLOCK_SIZE);
			end_py = (int)(hit_y * BLOCK_SIZE);
			l.img = img;
			l.x0 = (int)(data->mlx.player.pos_x * BLOCK_SIZE);
			l.y0 = (int)(data->mlx.player.pos_y * BLOCK_SIZE);
			l.x1 = end_px;
			l.y1 = end_py;
			l.col = col;
			draw_line_bresenham(&l);
		}
		// debug-end
		x += skip;
	}
}
