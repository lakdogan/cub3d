/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_state_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:43 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:44 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_update_anim
void	zombie_update_anim(t_zombie *z)
{
	z->anim_tick++;
	if (z->anim_tick >= ZOMBIE_ANIM_DELAY)
	{
		z->anim_tick = 0;
		z->frame++;
		if (z->frame >= ZOMBIE_FRAMES)
			z->frame = 0;
	}
	z->bob_phase += ZOMBIE_BOB_SPEED;
	if (z->bob_phase > 6.283185)
		z->bob_phase -= 6.283185;
}

// zombie_update_death
void	zombie_update_death(t_zombie *z)
{
	if (!z->dying || z->death_done)
		return ;
	z->death_tick++;
	if (z->death_tick >= ZOMBIE_DEATH_ANIM_DELAY)
	{
		z->death_tick = 0;
		z->death_frame++;
		if (z->death_frame >= ZOMBIE_DEATH_FRAMES - 1)
		{
			z->death_frame = ZOMBIE_DEATH_FRAMES - 1;
			z->death_done = 1;
		}
	}
}

// zombie_update_despawn
void	zombie_update_despawn(t_zombie *z)
{
	if (!z->death_done)
		return ;
	z->death_tick++;
	if (z->death_tick >= ZOMBIE_DESPAWN_DELAY)
	{
		z->active = 0;
		z->dying = 0;
		z->death_done = 0;
		z->death_tick = 0;
		z->hits = 0;
	}
}

// zombie_start_death
void	zombie_start_death(t_zombie *z)
{
	if (z->dying)
		return ;
	z->dying = 1;
	z->death_frame = 0;
	z->death_tick = 0;
	z->death_done = 0;
	z->bob_phase = 0.0;
}

// zombie_at_player_radius
int	zombie_at_player_radius(t_data *data, t_zombie *z)
{
	double	dx;
	double	dy;
	double	r;

	dx = data->mlx.player.center_x - z->center_x;
	dy = data->mlx.player.center_y - z->center_y;
	r = data->mlx.player.radius;
	return (dx * dx + dy * dy <= r * r);
}
