#include "cub3d.h"
#include "graphical.h"

void			draw_tex_column(t_raycol *rc, int start, int end);

// computes per-column jump offset based on distance
static int	get_jump_offset(t_data *data, double dist)
{
	if (dist <= 0.0)
		return (0);
	return ((int)(data->mlx.player.jump_offset / dist));
}

// computes the screen slice limits for the ray
static int	get_slice_limits(t_raycol *rc, int *start, int *end)
{
	double	line_height;

	if (rc->dist <= 0.0)
		return (0);
	line_height = (double)HEIGHT / rc->dist;
	*start = (int)(-line_height / 2.0 + (double)HEIGHT / 2.0 + 0.5);
	*end = (int)(line_height / 2.0 + (double)HEIGHT / 2.0);
	*start += rc->jump_offset;
	*end += rc->jump_offset;
	if (*start < 0)
		*start = 0;
	if (*end >= HEIGHT)
		*end = HEIGHT - 1;
	return (1);
}

// draws a wall slice based on distance
static void	draw_ray_column(t_raycol *rc)
{
	int		start;
	int		end;

	if (!get_slice_limits(rc, &start, &end))
	{
		if (rc->data && rc->data->mlx.wall_ends)
			rc->data->mlx.wall_ends[rc->x] = -1;
		return ;
	}
	if (rc->data && rc->data->mlx.wall_ends)
		rc->data->mlx.wall_ends[rc->x] = end;
	draw_tex_column(rc, start, end);
}

// casts a ray for one screen column
void	draw_column_at(t_data *data, mlx_image_t *img, int x)
{
	t_raycol	rc;

	rc.data = data;
	rc.img = img;
	rc.x = x;
	rc.camera_x = 2.0 * x / (double)img->width - 1.0;
	rc.ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x
		* rc.camera_x;
	rc.ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y
		* rc.camera_x;
	rc.side = 0;
	rc.dist = cast_ray_dda(data, rc.ray_dir_x, rc.ray_dir_y, &rc.side);
	rc.jump_offset = get_jump_offset(data, rc.dist);
	draw_ray_column(&rc);
}
