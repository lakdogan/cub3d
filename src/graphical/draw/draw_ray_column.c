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

static void	init_raycol(t_data *data, mlx_image_t *img, t_raycol *rc, int x)
{
	rc->data = data;
	rc->img = img;
	rc->x = x;
	rc->camera_x = 2.0 * x / (double)img->width - 1.0;
	rc->ray_dir_x = data->mlx.player.dir_x + data->mlx.player.plane_x
		* rc->camera_x;
	rc->ray_dir_y = data->mlx.player.dir_y + data->mlx.player.plane_y
		* rc->camera_x;
	rc->side = 0;
	rc->map_x = -1;
	rc->map_y = -1;
	rc->door_count = 0;
	rc->skip_alpha = 0;
}

static int	get_door_idx(int x, int i)
{
	return (x * DOOR_OVERLAYS + i);
}

static void	store_door_hits(t_data *data, t_raycol *rc, int x)
{
	int	i;
	int	idx;

	if (!data->mlx.door_hits)
		return ;
	data->mlx.door_hits[x] = rc->door_count;
	i = 0;
	while (i < rc->door_count)
	{
		idx = get_door_idx(x, i);
		data->mlx.door_dist[idx] = rc->door_dist_list[i];
		data->mlx.door_side[idx] = rc->door_side_list[i];
		data->mlx.door_map_x[idx] = rc->door_map_x_list[i];
		data->mlx.door_map_y[idx] = rc->door_map_y_list[i];
		i++;
	}
}

// casts a ray for one screen column
void	draw_column_at(t_data *data, mlx_image_t *img, int x)
{
	t_raycol	rc;

	init_raycol(data, img, &rc, x);
	rc.dist = cast_ray_dda(data, &rc);
	rc.jump_offset = get_jump_offset(data, rc.dist);
	draw_ray_column(&rc);
	store_door_hits(data, &rc, x);
}
