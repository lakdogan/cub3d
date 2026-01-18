/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_draw_limits_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:05 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:06 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_clamp_start
static int	zombie_clamp_start(int value)
{
	if (value < 0)
		return (0);
	return (value);
}

// zombie_clamp_end
static int	zombie_clamp_end(int value, int max)
{
	if (value >= max)
		return (max - 1);
	return (value);
}

// zombie_draw_limits
void	zombie_draw_limits(t_zombie_draw *dr)
{
	dr->start_y = -dr->sprite_h / 2 + HEIGHT / 2 + dr->jump_offset;
	dr->start_y += dr->bob + dr->y_offset;
	dr->end_y = dr->sprite_h / 2 + HEIGHT / 2 + dr->jump_offset;
	dr->end_y += dr->bob + dr->y_offset;
	dr->start_y = zombie_clamp_start(dr->start_y);
	dr->end_y = zombie_clamp_end(dr->end_y, HEIGHT);
	dr->start_x = -dr->sprite_w / 2 + dr->screen_x;
	dr->end_x = dr->sprite_w / 2 + dr->screen_x;
}
