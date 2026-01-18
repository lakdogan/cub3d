/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_pick_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:27 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:27 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_pick_right
static void	zombie_pick_right(t_data *data, t_zombie *z,
		t_zombie_pick *p)
{
	int	candidate;

	if (!zombie_tile_walkable(data, p->base_x + 1, p->base_y))
		return ;
	candidate = z->dist[p->idx + 1];
	if (candidate >= 0 && candidate < p->best_dist)
	{
		p->best_dist = candidate;
		z->target_x = p->base_x + 1;
		z->target_y = p->base_y;
	}
}

// zombie_pick_left
static void	zombie_pick_left(t_data *data, t_zombie *z,
		t_zombie_pick *p)
{
	int	candidate;

	if (!zombie_tile_walkable(data, p->base_x - 1, p->base_y))
		return ;
	candidate = z->dist[p->idx - 1];
	if (candidate >= 0 && candidate < p->best_dist)
	{
		p->best_dist = candidate;
		z->target_x = p->base_x - 1;
		z->target_y = p->base_y;
	}
}

// zombie_pick_down
static void	zombie_pick_down(t_data *data, t_zombie *z,
		t_zombie_pick *p)
{
	int	candidate;

	if (!zombie_tile_walkable(data, p->base_x, p->base_y + 1))
		return ;
	candidate = z->dist[p->idx + p->width];
	if (candidate >= 0 && candidate < p->best_dist)
	{
		p->best_dist = candidate;
		z->target_x = p->base_x;
		z->target_y = p->base_y + 1;
	}
}

// zombie_pick_up
static void	zombie_pick_up(t_data *data, t_zombie *z,
		t_zombie_pick *p)
{
	int	candidate;

	if (!zombie_tile_walkable(data, p->base_x, p->base_y - 1))
		return ;
	candidate = z->dist[p->idx - p->width];
	if (candidate >= 0 && candidate < p->best_dist)
	{
		p->best_dist = candidate;
		z->target_x = p->base_x;
		z->target_y = p->base_y - 1;
	}
}

// zombie_pick_next_tile
int	zombie_pick_next_tile(t_data *data, t_zombie *z, int map_x, int map_y)
{
	t_zombie_pick	p;

	p.base_x = map_x;
	p.base_y = map_y;
	p.width = data->map.width;
	p.idx = map_y * p.width + map_x;
	p.best_dist = z->dist[p.idx];
	if (p.best_dist <= 0)
		return (0);
	z->target_x = map_x;
	z->target_y = map_y;
	zombie_pick_right(data, z, &p);
	zombie_pick_left(data, z, &p);
	zombie_pick_down(data, z, &p);
	zombie_pick_up(data, z, &p);
	return (z->target_x != map_x || z->target_y != map_y);
}
