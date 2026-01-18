/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_draw_offsets_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:10 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:11 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <math.h>

// zombie_jump_offset
static int	zombie_jump_offset(t_zombie_draw *dr)
{
	double	denom;

	if (dr->transform_y <= 0.0)
		return (0);
	denom = dr->transform_y;
	if (denom < ZOMBIE_JUMP_MIN_DIST)
		denom = ZOMBIE_JUMP_MIN_DIST;
	return ((int)(dr->data->mlx.player.jump_offset / denom));
}

// zombie_draw_offsets
void	zombie_draw_offsets(t_zombie_draw *dr)
{
	dr->jump_offset = zombie_jump_offset(dr);
	dr->y_offset = ZOMBIE_Y_OFFSET;
	if (dr->z->dying || dr->z->death_done)
		dr->bob = 0;
	else
		dr->bob = (int)(sin(dr->z->bob_phase) * ZOMBIE_BOB_AMPLITUDE);
}
