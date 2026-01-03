#include "cub3d.h"
#include "graphical.h"

void	draw_tex_column(t_raycol *rc, int start, int end);

static int	get_jump_offset(t_data *data, double dist)
{
	if (dist <= 0.0)
		return (0);
	return ((int)(data->mlx.player.jump_offset / dist));
}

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

static int	get_door_idx(int x, int i)
{
	return (x * DOOR_OVERLAYS + i);
}

static void	init_door_rc(t_data *data, t_raycol *rc, int x, int i)
{
	int	idx;

	idx = get_door_idx(x, i);
	rc->data = data;
	rc->img = data->mlx.world.img;
	rc->x = x;
	rc->camera_x = 2.0 * x / (double)rc->img->width - 1.0;
	rc->ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x
		* rc->camera_x;
	rc->ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y
		* rc->camera_x;
	rc->dist = data->mlx.door_dist[idx];
	rc->side = data->mlx.door_side[idx];
	rc->map_x = data->mlx.door_map_x[idx];
	rc->map_y = data->mlx.door_map_y[idx];
	rc->jump_offset = get_jump_offset(data, rc->dist);
	rc->skip_alpha = 1;
}

static int	door_slice_end(t_data *data, t_raycol *rc, int start, int end)
{
	double	offset;
	int		height;
	int		cut;

	offset = door_offset(data, rc->map_x, rc->map_y);
	if (offset >= 1.0)
		return (start - 1);
	height = end - start + 1;
	cut = (int)((double)height * (1.0 - offset));
	if (cut <= 0)
		return (start - 1);
	return (start + cut - 1);
}

static void	draw_door_column(t_data *data, int x)
{
	t_raycol	rc;
	int			start;
	int			end;
	int			door_end;
	int			i;
	int			count;

	count = data->mlx.door_hits[x];
	i = count - 1;
	while (i >= 0)
	{
		init_door_rc(data, &rc, x, i);
		if (get_slice_limits(&rc, &start, &end))
		{
			door_end = door_slice_end(data, &rc, start, end);
			if (door_end >= start)
				draw_tex_column(&rc, start, door_end);
		}
		i--;
	}
}

void	draw_door_overlay(t_data *data)
{
	int	x;

	if (!data->mlx.door_hits)
		return ;
	x = 0;
	while (x < (int)data->mlx.world.img->width)
	{
		if (data->mlx.door_hits[x])
			draw_door_column(data, x);
		x++;
	}
}
