/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_bfs_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:22 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:23 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_bfs_reset
static void	zombie_bfs_reset(t_zombie_bfs *b)
{
	int	i;

	i = 0;
	while (i < b->size)
	{
		b->z->dist[i] = -1;
		i++;
	}
}

// zombie_bfs_init
static int	zombie_bfs_init(t_zombie_bfs *b, int start_x, int start_y)
{
	int	idx;

	if (!zombie_tile_walkable(b->data, start_x, start_y))
		return (0);
	b->head = 0;
	b->tail = 0;
	idx = start_y * b->width + start_x;
	b->z->dist[idx] = 0;
	b->z->queue[b->tail++] = idx;
	return (1);
}

// zombie_bfs_try
static void	zombie_bfs_try(t_zombie_bfs *b, int cur_idx, int next_x, int next_y)
{
	int	next_idx;

	if (!zombie_tile_walkable(b->data, next_x, next_y))
		return ;
	next_idx = next_y * b->width + next_x;
	if (b->z->dist[next_idx] >= 0)
		return ;
	b->z->dist[next_idx] = b->z->dist[cur_idx] + 1;
	b->z->queue[b->tail++] = next_idx;
}

// zombie_bfs_step
static void	zombie_bfs_step(t_zombie_bfs *b, int idx)
{
	int	x;
	int	y;

	x = idx % b->width;
	y = idx / b->width;
	zombie_bfs_try(b, idx, x + 1, y);
	zombie_bfs_try(b, idx, x - 1, y);
	zombie_bfs_try(b, idx, x, y + 1);
	zombie_bfs_try(b, idx, x, y - 1);
}

// zombie_build_distance_map
void	zombie_build_distance_map(t_data *data, t_zombie *z, int start_x,
		int start_y)
{
	t_zombie_bfs	b;
	int				idx;

	b.data = data;
	b.z = z;
	b.width = data->map.width;
	b.size = data->map.width * data->map.height;
	if (b.size <= 0 || z->dist_size < b.size || !z->dist || !z->queue)
		return ;
	zombie_bfs_reset(&b);
	if (!zombie_bfs_init(&b, start_x, start_y))
		return ;
	while (b.head < b.tail)
	{
		idx = z->queue[b.head++];
		zombie_bfs_step(&b, idx);
	}
}
