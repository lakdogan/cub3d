/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_knockback.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:12 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:12 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

// zombie_knock_init
static void	zombie_knock_init(t_zombie_knock *k,
		double dir_x, double dir_y)
{
	k->dir_x = dir_x;
	k->dir_y = dir_y;
	k->remaining = ZOMBIE_KNOCKBACK_TILES * (double)BLOCK_SIZE;
	k->step = (double)BLOCK_SIZE * 0.25;
	if (k->step <= 0.0)
		k->step = 1.0;
}

// zombie_knock_step
static int	zombie_knock_step(t_data *data, t_zombie *z, t_zombie_knock *k)
{
	int	moved;

	k->move = k->step;
	if (k->move > k->remaining)
		k->move = k->remaining;
	k->next_x = z->center_x + k->dir_x * k->move;
	k->next_y = z->center_y + k->dir_y * k->move;
	k->cur_x = z->center_x;
	k->cur_y = z->center_y;
	moved = 0;
	if (!zombie_blocked(data, z, k->next_x, k->cur_y))
	{
		z->center_x = k->next_x;
		moved = 1;
	}
	if (!zombie_blocked(data, z, k->cur_x, k->next_y))
	{
		z->center_y = k->next_y;
		moved = 1;
	}
	if (!moved)
		return (0);
	k->remaining -= k->move;
	return (1);
}

// zombie_knockback
void	zombie_knockback(t_data *data, t_zombie *z,
		double dir_x, double dir_y)
{
	t_zombie_knock	k;

	zombie_knock_init(&k, dir_x, dir_y);
	if (k.remaining <= 0.0)
		return ;
	while (k.remaining > 0.0)
	{
		if (!zombie_knock_step(data, z, &k))
			break ;
	}
}
