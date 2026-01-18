/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_minimap_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:02 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:02 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_minimap_center
static void	zombie_minimap_center(t_data *data, t_zombie *z, int *out_x,
		int *out_y)
{
	double	pos_x;
	double	pos_y;

	pos_x = z->center_x / (double)BLOCK_SIZE;
	pos_y = z->center_y / (double)BLOCK_SIZE;
	*out_x = (int)((pos_x - data->mlx.minimap.view_x)
			* data->mlx.minimap.tile_size);
	*out_y = (int)((pos_y - data->mlx.minimap.view_y)
			* data->mlx.minimap.tile_size);
}

// zombie_draw_dot
static void	zombie_draw_dot(t_data *data, int base_x, int base_y, int radius)
{
	int	x;
	int	y;

	y = -radius;
	while (y <= radius)
	{
		x = -radius;
		while (x <= radius)
		{
			if (x * x + y * y <= radius * radius)
				put_pixel(data->mlx.minimap.img, base_x + x, base_y + y,
					ft_pixel(40, 200, 80, 255));
			x++;
		}
		y++;
	}
}

// draw_zombie_minimap
void	draw_zombie_minimap(t_data *data)
{
	t_zombie	*z;
	int			base_x;
	int			base_y;
	int			radius;

	z = &data->mlx.zombie;
	if (!z->active || !data->mlx.player.already_initialized)
		return ;
	zombie_minimap_center(data, z, &base_x, &base_y);
	radius = data->mlx.minimap.tile_size / 4;
	zombie_draw_dot(data, base_x, base_y, radius);
}
