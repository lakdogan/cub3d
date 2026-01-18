/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_slice_bonus.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:15 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:16 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d_bonus.h"
#include "../../../../../includes/graphical_bonus.h"

void	draw_tex_column(t_raycol *rc, int start, int end);

// ray_slice_limits
int	ray_slice_limits(t_raycol *rc, int *start, int *end)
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

// ray_draw_column
void	ray_draw_column(t_raycol *rc)
{
	int	start;
	int	end;

	if (!ray_slice_limits(rc, &start, &end))
	{
		if (rc->data && rc->data->mlx.wall_ends)
			rc->data->mlx.wall_ends[rc->x] = -1;
		return ;
	}
	if (rc->data && rc->data->mlx.wall_ends)
		rc->data->mlx.wall_ends[rc->x] = end;
	draw_tex_column(rc, start, end);
}
