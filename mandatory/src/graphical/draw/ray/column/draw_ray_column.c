/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:10 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:11 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d.h"
#include "../../../../../includes/graphical.h"

// draw_column_at
void	draw_column_at(t_data *data, mlx_image_t *img, int x)
{
	t_raycol	rc;

	init_raycol(data, img, &rc, x);
	rc.dist = cast_ray_dda(data, &rc);
	ray_draw_column(&rc);
}
