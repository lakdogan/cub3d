/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:10 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:11 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d_bonus.h"
#include "../../../../../includes/graphical_bonus.h"

// draw_column_at
void	draw_column_at(t_data *data, mlx_image_t *img, int x)
{
	t_raycol	rc;

	init_raycol(data, img, &rc, x);
	rc.dist = cast_ray_dda(data, &rc);
	rc.jump_offset = ray_jump_offset(data, rc.dist);
	ray_draw_column(&rc);
	ray_store_depth_buffer(data, &rc, x);
	ray_store_door_hits(data, &rc, x);
}
