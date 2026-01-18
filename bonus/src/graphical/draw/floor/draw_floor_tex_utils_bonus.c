/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_floor_tex_utils_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:05 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:05 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <math.h>

// wraps a texture coordinate to valid range
static int	wrap_tex_coord(double v, int size)
{
	double	f;
	int		c;

	f = v - floor(v);
	if (f < 0.0)
		f += 1.0;
	c = (int)(f * size);
	if (c >= size)
		c = size - 1;
	return (c);
}

// returns texture color for current floor position
uint32_t	floor_tex_color(t_floorcast *fc)
{
	int		tx;
	int		ty;
	int		idx;
	double	fx;
	double	fy;

	fx = fc->floor_x * FLOOR_TEX_REPEAT_X;
	fy = fc->floor_y * FLOOR_TEX_REPEAT_Y;
	tx = wrap_tex_coord(fx, fc->tex_w);
	ty = wrap_tex_coord(fy, fc->tex_h);
	idx = (ty * fc->tex_w + tx) * 4;
	return (ft_pixel(fc->tex[idx], fc->tex[idx + 1], fc->tex[idx + 2],
			fc->tex[idx + 3]));
}
