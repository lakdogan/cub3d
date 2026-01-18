/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_draw_size_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:20 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:21 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <math.h>

// zombie_draw_size
int	zombie_draw_size(t_zombie_draw *dr)
{
	dr->sprite_h = (int)fabs((double)HEIGHT / dr->transform_y);
	dr->sprite_h = (int)(dr->sprite_h * ZOMBIE_SCALE);
	dr->sprite_w = (int)((double)dr->sprite_h
			* (double)dr->tex->width / (double)dr->tex->height);
	if (dr->sprite_h <= 0 || dr->sprite_w <= 0)
		return (0);
	return (1);
}
