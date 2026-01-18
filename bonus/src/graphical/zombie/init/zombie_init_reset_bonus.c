/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_init_reset_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:51 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:24:04 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_reset_motion
static void	zombie_reset_motion(t_zombie *z)
{
	z->center_x = 0.0;
	z->center_y = 0.0;
	z->speed = ZOMBIE_SPEED;
	z->radius = BLOCK_SIZE * 0.2;
	z->bob_phase = 0.0;
	z->knock_dir_x = 0.0;
	z->knock_dir_y = 0.0;
	z->knock_remaining = 0.0;
	z->knock_step = 0.0;
	z->knock_active = 0;
}

// zombie_reset_state
static void	zombie_reset_state(t_zombie *z)
{
	z->frame = 0;
	z->anim_tick = 0;
	z->dir = 0;
	z->active = 0;
	z->hits = 0;
	z->dying = 0;
	z->death_frame = 0;
	z->death_tick = 0;
	z->death_done = 0;
}

// zombie_reset_path
static void	zombie_reset_path(t_zombie *z)
{
	z->path_tick = 0;
	z->target_x = -1;
	z->target_y = -1;
	z->last_player_x = -1;
	z->last_player_y = -1;
	z->dist_size = 0;
	z->dist = NULL;
	z->queue = NULL;
}

// zombie_reset_all
void	zombie_reset_all(t_zombie *z)
{
	zombie_reset_motion(z);
	zombie_reset_state(z);
	zombie_reset_path(z);
}
