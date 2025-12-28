#include "cub3d.h"
#include "graphical.h"

// draws a vertical line of the image
static void	draw_vertical_line(t_vline *vline)
{
	int	y;

	y = vline->start;
	while (y <= vline->end)
	{
		put_pixel(vline->img, vline->x, y, vline->color);
		y++;
	}
}

// returns color code for NSWE walls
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

// draws a wall slice based on distance
static void	draw_ray_column(t_raycol *rc)
{
	double	line_height;
	int		start;
	int		end;
	t_vline	vline;

	if (rc->dist <= 0.0)
		return ;
	line_height = (double)HEIGHT / rc->dist;
	start = (int)(-line_height / 2.0 + (double)HEIGHT / 2.0 + 0.5);
	end = (int)(line_height / 2.0 + (double)HEIGHT / 2.0);
	start += rc->jump_offset;
	end += rc->jump_offset;
	if (start < 0)
		start = 0;
	if (end >= HEIGHT)
		end = HEIGHT - 1;
	vline.img = rc->img;
	vline.x = rc->x;
	vline.start = start;
	vline.end = end;
	vline.color = rc->color;
	draw_vertical_line(&vline);
}

// casts a ray for one screen column
void	draw_column_at(t_data *data, mlx_image_t *img, int x)
{
	t_raycol	rc;

	rc.img = img;
	rc.x = x;
	rc.camera_x = 2.0 * x / (double)img->width - 1.0;
	rc.ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x
		* rc.camera_x;
	rc.ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y
		* rc.camera_x;
	rc.side = 0;
	rc.dist = cast_ray_dda(data, rc.ray_dir_x, rc.ray_dir_y, &rc.side);
	rc.color = get_wall_color(rc.side, rc.ray_dir_x, rc.ray_dir_y);
	rc.jump_offset = (int)data->mlx.player.jump_offset;
	draw_ray_column(&rc);
}
