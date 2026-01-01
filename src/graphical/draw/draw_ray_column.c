#include "cub3d.h"
#include "graphical.h"
#include <math.h>

// picks the wall texture based on ray direction
static xpm_t	*pick_wall_xpm(t_data *data, int side, double ray_dir_x,
		double ray_dir_y)
{
	if (side == 0)
	{
		if (ray_dir_x > 0.0)
			return (data->mlx.west_xpm);
		return (data->mlx.east_xpm);
	}
	if (ray_dir_y > 0.0)
		return (data->mlx.north_xpm);
	return (data->mlx.south_xpm);
}

// calculates wall hit position for texture mapping
static double	get_wall_x(t_data *data, int side, double dist,
		double ray_dir_x, double ray_dir_y)
{
	double	wall_x;

	if (side == 0)
		wall_x = data->mlx.player.pos_y + dist * ray_dir_y;
	else
		wall_x = data->mlx.player.pos_x + dist * ray_dir_x;
	wall_x -= floor(wall_x);
	return (wall_x);
}

// picks fallback wall color when texture is missing
static uint32_t	get_wall_fallback_color(int side, double ray_dir_x,
		double ray_dir_y)
{
	if (side == 0)
	{
		if (ray_dir_x > 0.0)
			return (ft_pixel(200, 60, 60, 255));
		return (ft_pixel(60, 200, 60, 255));
	}
	if (ray_dir_y > 0.0)
		return (ft_pixel(60, 60, 200, 255));
	return (ft_pixel(200, 200, 60, 255));
}

// draws a solid wall column
static void	draw_fallback_column(t_raycol *rc, int start, int end)
{
	uint32_t	color;
	int			y;

	color = get_wall_fallback_color(rc->side, rc->ray_dir_x, rc->ray_dir_y);
	y = start;
	while (y <= end)
	{
		put_pixel(rc->img, rc->x, y, color);
		y++;
	}
}

// computes per-column jump offset based on distance
static int	get_jump_offset(t_data *data, double dist)
{
	if (dist <= 0.0)
		return (0);
	return ((int)(data->mlx.player.jump_offset / dist));
}

// initializes wall texture sampling values
static int	init_walltex(t_raycol *rc, int start, int end, t_walltex *wt)
{
	double	wall_x;
	xpm_t	*xpm;
	double	line_h;

	if (start > end)
		return (0);
	xpm = pick_wall_xpm(rc->data, rc->side, rc->ray_dir_x, rc->ray_dir_y);
	if (!xpm)
		return (0);
	wall_x = get_wall_x(rc->data, rc->side, rc->dist,
			rc->ray_dir_x, rc->ray_dir_y);
	wt->tex = xpm->texture.pixels;
	wt->tex_w = (int)xpm->texture.width;
	wt->tex_h = (int)xpm->texture.height;
	wt->tex_x = (int)(wall_x * (double)wt->tex_w);
	if ((rc->side == 0 && rc->ray_dir_x < 0.0)
		|| (rc->side == 1 && rc->ray_dir_y > 0.0))
		wt->tex_x = wt->tex_w - wt->tex_x - 1;
	line_h = (double)HEIGHT / rc->dist;
	wt->step = (double)wt->tex_h / (double)line_h;
	wt->tex_pos = 0.0;
	return (1);
}

// draws textured wall pixels
static void	draw_tex_pixels(t_raycol *rc, t_walltex *wt, int start, int end)
{
	int			y;
	int			ty;
	int			idx;
	double		raw_start;

	raw_start = -((double)HEIGHT / rc->dist) / 2.0;
	raw_start += (double)HEIGHT / 2.0 + 0.5 + rc->jump_offset;
	wt->tex_pos = (start - raw_start) * wt->step;
	y = start;
	while (y <= end)
	{
		ty = (int)wt->tex_pos;
		if (ty < 0)
			ty = 0;
		if (ty >= wt->tex_h)
			ty = wt->tex_h - 1;
		idx = (ty * wt->tex_w + wt->tex_x) * 4;
		put_pixel(rc->img, rc->x, y, ft_pixel(wt->tex[idx],
				wt->tex[idx + 1], wt->tex[idx + 2],
				wt->tex[idx + 3]));
		wt->tex_pos += wt->step;
		y++;
	}
}

// draws a textured wall slice
static void	draw_tex_column(t_raycol *rc, int start, int end)
{
	t_walltex	wt;

	if (!init_walltex(rc, start, end, &wt))
	{
		draw_fallback_column(rc, start, end);
		return ;
	}
	draw_tex_pixels(rc, &wt, start, end);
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
