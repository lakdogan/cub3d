/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_fallback.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:05 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:05 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d.h"
#include "../../../../../includes/graphical.h"

// picks fallback wall color when texture is missing
static uint32_t	get_wall_fallback_color(t_raycol *rc)
{
	if (rc->side == 0)
	{
		if (rc->ray_dir_x > 0.0)
			return (ft_pixel(200, 60, 60, 255));
		return (ft_pixel(60, 200, 60, 255));
	}
	if (rc->ray_dir_y > 0.0)
		return (ft_pixel(60, 60, 200, 255));
	return (ft_pixel(200, 200, 60, 255));
}

// draws a solid wall column
void	draw_fallback_column(t_raycol *rc, int start, int end)
{
	uint32_t	color;
	int			y;

	color = get_wall_fallback_color(rc);
	y = start;
	while (y <= end)
	{
		put_pixel(rc->img, rc->x, y, color);
		y++;
	}
}
