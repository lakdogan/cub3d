#include "cub3d.h"
#include "graphical.h"

// draws all rays on the minimap
void			draw_all_rays(t_data *data, mlx_image_t *minimap);

// casts a single ray and returns distance
static double	cast_single_ray(t_data *data, double ray_dir_x,
		double ray_dir_y)
{
	int	side;

	side = 0;
	return (cast_ray_dda(data, ray_dir_x, ray_dir_y, &side));
}

// draws one ray on the minimap
static void	draw_single_ray(t_data *data, mlx_image_t *minimap,
		double ray_dir_x, double ray_dir_y)
{
	double		dist;
	double		hit_x;
	double		hit_y;
	t_line		line;
	uint32_t	col;

	dist = cast_single_ray(data, ray_dir_x, ray_dir_y);
	if (dist <= 0.0)
		return ;
	hit_x = data->mlx.player.pos_x + ray_dir_x * dist;
	hit_y = data->mlx.player.pos_y + ray_dir_y * dist;
	col = ft_pixel(255, 255, 0, 255);
	line.img = minimap;
	line.x0 = (int)((data->mlx.player.pos_x - data->mlx.minimap.view_x)
			* data->mlx.minimap.tile_size);
	line.y0 = (int)((data->mlx.player.pos_y - data->mlx.minimap.view_y)
			* data->mlx.minimap.tile_size);
	line.x1 = (int)((hit_x - data->mlx.minimap.view_x)
			* data->mlx.minimap.tile_size);
	line.y1 = (int)((hit_y - data->mlx.minimap.view_y)
			* data->mlx.minimap.tile_size);
	line.col = col;
	draw_line_bresenham(&line);
}

// draws the debug rays on the minimap
void	draw_first_ray(t_data *data)
{
	mlx_image_t	*minimap;

	minimap = data->mlx.minimap.img;
	draw_all_rays(data, minimap);
}

// updates player tile position for ray drawing
void	get_tile_pos(t_data *data)
{
	data->mlx.player.pos_x = data->mlx.player.center_x / (double)BLOCK_SIZE;
	data->mlx.player.pos_y = data->mlx.player.center_y / (double)BLOCK_SIZE;
	data->mlx.player.map_x = (int)data->mlx.player.pos_x;
	data->mlx.player.map_y = (int)data->mlx.player.pos_y;
}

// iterates minimap columns and draws rays
void	draw_all_rays(t_data *data, mlx_image_t *minimap)
{
	int		x;
	double	camera_x;
	double	ray_dir_x;
	double	ray_dir_y;

	get_tile_pos(data);
	x = 0;
	while (x < (int)minimap->width)
	{
		camera_x = 2.0 * x / (double)minimap->width - 1.0;
		ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x
			* camera_x;
		ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y
			* camera_x;
		draw_single_ray(data, minimap, ray_dir_x, ray_dir_y);
		x++;
	}
}
