/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_hit_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:38 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:23:33 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <math.h>

// zombie_hit_ready
static int	zombie_hit_ready(t_data *data, t_zombie *z)
{
	if (!z->active || z->dying || z->death_done)
		return (0);
	if (!data->mlx.player.already_initialized)
		return (0);
	return (1);
}

// zombie_hit_in_range
static int	zombie_hit_in_range(t_data *data, t_zombie *z, t_zombie_hit *h)
{
	h->dx = z->center_x - data->mlx.player.center_x;
	h->dy = z->center_y - data->mlx.player.center_y;
	h->dist2 = h->dx * h->dx + h->dy * h->dy;
	if ((BLOCK_SIZE * 0.8) <= 0.0)
		return (0);
	if (h->dist2 > (BLOCK_SIZE * 0.8) * (BLOCK_SIZE * 0.8))
		return (0);
	return (1);
}

// zombie_hit_in_front
static int	zombie_hit_in_front(t_data *data, t_zombie_hit *h)
{
	if (h->dist2 <= 0.0001)
	{
		h->dist = 0.0;
		h->dot = 1.0;
		return (1);
	}
	h->dist = sqrt(h->dist2);
	h->dot = (h->dx * data->mlx.player.dir_x + h->dy * data->mlx.player.dir_y)
		/ h->dist;
	if (h->dot < WEAPON_HIT_DOT_MIN)
		return (0);
	return (1);
}

// zombie_apply_hit
static void	zombie_apply_hit(t_data *data, t_zombie *z, t_zombie_hit *h)
{
	z->hits++;
	if (z->hits >= ZOMBIE_HITS_TO_KILL)
	{
		zombie_start_death(z);
		return ;
	}
	if (h->dist <= 0.0001)
		zombie_knockback(data, z, data->mlx.player.dir_x,
			data->mlx.player.dir_y);
	else
		zombie_knockback(data, z, h->dx / h->dist, h->dy / h->dist);
	z->path_tick = ZOMBIE_PATH_DELAY;
}

// zombie_try_hit
void	zombie_try_hit(t_data *data)
{
	t_zombie		*z;
	t_zombie_hit	h;

	z = &data->mlx.zombie;
	if (!zombie_hit_ready(data, z))
		return ;
	if (!zombie_hit_in_range(data, z, &h))
		return ;
	if (!zombie_hit_in_front(data, &h))
		return ;
	zombie_apply_hit(data, z, &h);
}
