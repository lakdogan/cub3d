/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_move_step_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:17 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:17 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <math.h>

// zombie_step_init
static int	zombie_step_init(t_zombie *z, t_zombie_step *s,
		double target_x, double target_y)
{
	s->dx = target_x - z->center_x;
	s->dy = target_y - z->center_y;
	s->dist = sqrt(s->dx * s->dx + s->dy * s->dy);
	if (s->dist <= 0.1)
		return (0);
	s->step = z->speed;
	if (s->step > s->dist)
		s->step = s->dist;
	return (1);
}

// zombie_step_apply
static int	zombie_step_apply(t_data *data, t_zombie *z, t_zombie_step *s)
{
	double	next_x;
	double	next_y;
	double	cur_x;
	double	cur_y;
	int		moved;

	next_x = z->center_x + s->dx / s->dist * s->step;
	next_y = z->center_y + s->dy / s->dist * s->step;
	cur_x = z->center_x;
	cur_y = z->center_y;
	moved = 0;
	if (!zombie_blocked(data, z, next_x, cur_y))
	{
		z->center_x = next_x;
		moved = 1;
	}
	if (!zombie_blocked(data, z, cur_x, next_y))
	{
		z->center_y = next_y;
		moved = 1;
	}
	return (moved);
}

// zombie_move_towards
int	zombie_move_towards(t_data *data, t_zombie *z,
		double target_x, double target_y)
{
	t_zombie_step	s;

	if (!zombie_step_init(z, &s, target_x, target_y))
		return (0);
	return (zombie_step_apply(data, z, &s));
}

// zombie_move_to_tile
int	zombie_move_to_tile(t_data *data, t_zombie *z, int tile_x, int tile_y)
{
	double	target_x;
	double	target_y;

	target_x = (tile_x + 0.5) * BLOCK_SIZE;
	target_y = (tile_y + 0.5) * BLOCK_SIZE;
	return (zombie_move_towards(data, z, target_x, target_y));
}
