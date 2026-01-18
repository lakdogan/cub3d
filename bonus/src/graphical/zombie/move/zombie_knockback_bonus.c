/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_knockback_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:12 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/18 19:43:13 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_knock_reset
static void	zombie_knock_reset(t_zombie *z)
{
	z->knock_active = 0;
	z->knock_remaining = 0.0;
	z->knock_dir_x = 0.0;
	z->knock_dir_y = 0.0;
}

// zombie_knock_init
static void	zombie_knock_init(t_zombie *z, double dir_x, double dir_y)
{
	z->knock_active = 1;
	z->knock_dir_x = dir_x;
	z->knock_dir_y = dir_y;
	z->knock_remaining = ZOMBIE_KNOCKBACK_TILES * (double)BLOCK_SIZE;
	z->knock_step = (double)BLOCK_SIZE * 0.2;
	if (z->knock_step <= 0.0)
		z->knock_step = 1.0;
}

// zombie_knock_step
static int	zombie_knock_step(t_data *data, t_zombie *z)
{
	t_zombie_knock	k;
	int				moved;

	k.move = z->knock_step;
	if (k.move > z->knock_remaining)
		k.move = z->knock_remaining;
	k.next_x = z->center_x + z->knock_dir_x * k.move;
	k.next_y = z->center_y + z->knock_dir_y * k.move;
	moved = 0;
	if (!zombie_blocked(data, z, k.next_x, z->center_y))
	{
		z->center_x = k.next_x;
		moved = 1;
	}
	if (!zombie_blocked(data, z, z->center_x, k.next_y))
	{
		z->center_y = k.next_y;
		moved = 1;
	}
	if (!moved)
		return (0);
	z->knock_remaining -= k.move;
	return (1);
}

// zombie_knockback_update
int	zombie_knockback_update(t_data *data, t_zombie *z)
{
	if (!z->knock_active)
		return (0);
	if (z->knock_remaining <= 0.0)
	{
		zombie_knock_reset(z);
		return (0);
	}
	if (!zombie_knock_step(data, z))
	{
		zombie_knock_reset(z);
		return (0);
	}
	if (z->knock_remaining <= 0.0)
		zombie_knock_reset(z);
	return (1);
}

// zombie_knockback
void	zombie_knockback(t_data *data, t_zombie *z, double dir_x, double dir_y)
{
	(void)data;
	zombie_knock_init(z, dir_x, dir_y);
}
