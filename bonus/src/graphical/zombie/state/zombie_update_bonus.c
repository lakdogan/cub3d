/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_update_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:48 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:49 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_ready
static int	zombie_ready(t_data *data, t_zombie *z)
{
	if (!z->active || !data->mlx.player.already_initialized)
		return (0);
	if (!z->dist || !z->queue || z->dist_size <= 0)
		return (0);
	return (1);
}

// zombie_update_path
static void	zombie_update_path(t_data *data, t_zombie *z, int player_x,
		int player_y)
{
	z->path_tick++;
	if (player_x != z->last_player_x || player_y != z->last_player_y
		|| z->path_tick >= ZOMBIE_PATH_DELAY)
	{
		z->path_tick = 0;
		zombie_build_distance_map(data, z, player_x, player_y);
		z->last_player_x = player_x;
		z->last_player_y = player_y;
	}
}

// zombie_update_alive
static void	zombie_update_alive(t_data *data, t_zombie *z)
{
	int	player_x;
	int	player_y;
	int	zx;
	int	zy;

	player_x = (int)(data->mlx.player.center_x / (double)BLOCK_SIZE);
	player_y = (int)(data->mlx.player.center_y / (double)BLOCK_SIZE);
	zombie_update_anim(z);
	if (zombie_knockback_update(data, z))
		return ;
	if (zombie_at_player_radius(data, z))
		return ;
	zombie_update_path(data, z, player_x, player_y);
	zx = (int)(z->center_x / (double)BLOCK_SIZE);
	zy = (int)(z->center_y / (double)BLOCK_SIZE);
	if (!zombie_tile_walkable(data, zx, zy))
		return ;
	if (zx == player_x && zy == player_y)
	{
		zombie_move_towards(data, z, data->mlx.player.center_x,
			data->mlx.player.center_y);
		return ;
	}
	if (zombie_pick_next_tile(data, z, zx, zy))
		zombie_move_to_tile(data, z, z->target_x, z->target_y);
}

// update_zombie
void	update_zombie(t_data *data)
{
	t_zombie	*z;

	z = &data->mlx.zombie;
	if (!zombie_ready(data, z))
		return ;
	if (z->dying)
	{
		zombie_update_death(z);
		zombie_update_despawn(z);
		return ;
	}
	zombie_update_alive(data, z);
}
