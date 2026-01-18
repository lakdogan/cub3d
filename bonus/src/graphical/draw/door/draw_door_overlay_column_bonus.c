/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_door_overlay_column_bonus.c                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:30 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:30 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

void	draw_tex_column(t_raycol *rc, int start, int end);

// draw_door_column
void	draw_door_column(t_data *data, int x)
{
	t_raycol	rc;
	int			start;
	int			end;
	int			door_end;
	int			i;

	i = data->mlx.door_hits[x] - 1;
	while (i >= 0)
	{
		door_overlay_init_raycol(data, &rc, x, i);
		if (ray_slice_limits(&rc, &start, &end))
		{
			door_end = door_slice_end(data, &rc, start, end);
			if (door_end >= start)
				draw_tex_column(&rc, start, door_end);
		}
		i--;
	}
}
