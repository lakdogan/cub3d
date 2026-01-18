/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_tex_init_bonus.c                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:00 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:01 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d_bonus.h"
#include "../../../../../includes/graphical_bonus.h"
#include <math.h>

static xpm_t	*ray_pick_door_xpm(t_raycol *rc)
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

static xpm_t	*ray_pick_wall_xpm(t_raycol *rc)
{
	xpm_t	*door;

	door = ray_pick_door_xpm(rc);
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

// ray_wall_x
static double	ray_wall_x(t_raycol *rc)
{
	double	wall_x;

	if (rc->side == 0)
		wall_x = rc->data->mlx.player.pos_y + rc->dist * rc->ray_dir_y;
	else
		wall_x = rc->data->mlx.player.pos_x + rc->dist * rc->ray_dir_x;
	wall_x -= floor(wall_x);
	return (wall_x);
}

// ray_walltex_init
int	ray_walltex_init(t_raycol *rc, int start, int end, t_walltex *wt)
{
	double	wall_x;
	xpm_t	*xpm;
	double	line_h;

	if (start > end)
		return (0);
	xpm = ray_pick_wall_xpm(rc);
	if (!xpm)
		return (0);
	wall_x = ray_wall_x(rc);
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
