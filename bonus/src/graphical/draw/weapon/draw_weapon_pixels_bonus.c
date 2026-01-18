/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_weapon_pixels_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:22 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:22 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// weapon_draw_row
static void	weapon_draw_row(t_weapon_draw *wd, int row)
{
	int				x;
	int				src_x;
	int				src_y;
	int				idx;
	const uint8_t	*pix;

	pix = wd->tex->pixels;
	src_y = (row * (int)wd->tex->height) / wd->draw_h;
	x = 0;
	while (x < wd->draw_w)
	{
		src_x = (x * (int)wd->tex->width) / wd->draw_w;
		idx = (src_y * (int)wd->tex->width + src_x) * 4;
		if (pix[idx + 3] != 0)
			put_pixel(wd->data->mlx.world.img, wd->off_x + x,
				wd->off_y + row, ft_pixel(pix[idx], pix[idx + 1],
					pix[idx + 2], pix[idx + 3]));
		x++;
	}
}

// weapon_draw_pixels
void	weapon_draw_pixels(t_weapon_draw *wd)
{
	int	y;

	y = 0;
	while (y < wd->draw_h)
	{
		weapon_draw_row(wd, y);
		y++;
	}
}
