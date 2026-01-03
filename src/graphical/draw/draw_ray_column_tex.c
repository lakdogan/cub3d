#include "cub3d.h"
#include "graphical.h"
#include <math.h>

void	draw_fallback_column(t_raycol *rc, int start, int end);

static xpm_t	*pick_door_xpm(t_raycol *rc)
{
	char	c;

	if (!rc->data->map.grid)
		return (NULL);
	if (!in_bounds(rc->data, rc->map_x, rc->map_y))
		return (NULL);
	c = rc->data->map.grid[rc->map_y][rc->map_x];
	if (c != DOOR_CLOSED)
		return (NULL);
	return (rc->data->mlx.door_xpm[0]);
}

// picks the wall texture based on ray direction
static xpm_t	*pick_wall_xpm(t_raycol *rc)
{
	xpm_t	*door;

	door = pick_door_xpm(rc);
	if (door)
		return (door);
	if (rc->side == 0)
	{
		if (rc->ray_dir_x > 0.0)
			return (rc->data->mlx.west_xpm);
		return (rc->data->mlx.east_xpm);
	}
	if (rc->ray_dir_y > 0.0)
		return (rc->data->mlx.north_xpm);
	return (rc->data->mlx.south_xpm);
}

// calculates wall hit position for texture mapping
static double	get_wall_x(t_raycol *rc)
{
	double	wall_x;

	if (rc->side == 0)
		wall_x = rc->data->mlx.player.pos_y + rc->dist * rc->ray_dir_y;
	else
		wall_x = rc->data->mlx.player.pos_x + rc->dist * rc->ray_dir_x;
	wall_x -= floor(wall_x);
	return (wall_x);
}

// initializes wall texture sampling values
static int	init_walltex(t_raycol *rc, int start, int end, t_walltex *wt)
{
	double	wall_x;
	xpm_t	*xpm;
	double	line_h;

	if (start > end)
		return (0);
	xpm = pick_wall_xpm(rc);
	if (!xpm)
		return (0);
	wall_x = get_wall_x(rc);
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
		if (!rc->skip_alpha || wt->tex[idx + 3] != 0)
			put_pixel(rc->img, rc->x, y, ft_pixel(wt->tex[idx],
					wt->tex[idx + 1], wt->tex[idx + 2],
					wt->tex[idx + 3]));
		wt->tex_pos += wt->step;
		y++;
	}
}

// draws a textured wall slice
void	draw_tex_column(t_raycol *rc, int start, int end)
{
	t_walltex	wt;

	if (!init_walltex(rc, start, end, &wt))
	{
		draw_fallback_column(rc, start, end);
		return ;
	}
	draw_tex_pixels(rc, &wt, start, end);
}
