/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_draw_column_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:09:59 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:00 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_tex_x
static int	zombie_tex_x(t_zombie_draw *dr, int stripe)
{
	int	tex_x;

	tex_x = (int)((double)(stripe - dr->start_x)
			* (double)dr->tex->width / (double)dr->sprite_w);
	if (tex_x < 0 || tex_x >= (int)dr->tex->width)
		return (-1);
	return (tex_x);
}

// zombie_tex_y
static int	zombie_tex_y(t_zombie_draw *dr, int y)
{
	int	tex_y;

	tex_y = (int)((double)(y - dr->start_y)
			* (double)dr->tex->height / (double)dr->sprite_h);
	if (tex_y < 0 || tex_y >= (int)dr->tex->height)
		return (-1);
	return (tex_y);
}

// zombie_draw_pixel
static void	zombie_draw_pixel(t_zombie_draw *dr, int stripe,
		int y, int tex_x)
{
	int	tex_y;
	int	idx;

	tex_y = zombie_tex_y(dr, y);
	if (tex_y < 0)
		return ;
	idx = (tex_y * (int)dr->tex->width + tex_x) * 4;
	if (dr->pix[idx + 3] != 0)
		put_pixel(dr->data->mlx.world.img, stripe, y,
			ft_pixel(dr->pix[idx], dr->pix[idx + 1],
				dr->pix[idx + 2], dr->pix[idx + 3]));
}

// zombie_draw_column_pixels
static void	zombie_draw_column_pixels(t_zombie_draw *dr,
		int stripe, int tex_x)
{
	int	y;

	y = dr->start_y;
	while (y < dr->end_y)
	{
		zombie_draw_pixel(dr, stripe, y, tex_x);
		y++;
	}
}

// zombie_draw_column
void	zombie_draw_column(t_zombie_draw *dr, int stripe)
{
	int	tex_x;

	tex_x = zombie_tex_x(dr, stripe);
	if (tex_x < 0)
		return ;
	zombie_draw_column_pixels(dr, stripe, tex_x);
}
