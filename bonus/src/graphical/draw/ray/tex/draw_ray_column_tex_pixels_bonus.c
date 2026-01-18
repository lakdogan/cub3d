/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_tex_pixels_bonus.c                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:46 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:50 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d_bonus.h"
#include "../../../../../includes/graphical_bonus.h"

// ray_draw_tex_pixels
void	ray_draw_tex_pixels(t_raycol *rc, t_walltex *wt, int start, int end)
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
