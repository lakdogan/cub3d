/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_weapon_anim_bonus.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:42 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:42 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// update_weapon_swing
void	update_weapon_swing(t_data *data)
{
	if (!data->mlx.player.swinging)
		return ;
	data->mlx.player.swing_frame++;
	if (data->mlx.player.swing_frame >= WEAPON_SWING_FRAMES)
	{
		data->mlx.player.swing_frame = 0;
		data->mlx.player.swinging = 0;
	}
}

// update_weapon_idle
void	update_weapon_idle(t_data *data)
{
	if (data->mlx.player.swinging)
		return ;
	data->mlx.player.idle_tick++;
	if (data->mlx.player.idle_tick < WEAPON_IDLE_DELAY)
		return ;
	data->mlx.player.idle_tick = 0;
	data->mlx.player.idle_frame++;
	if (data->mlx.player.idle_frame >= WEAPON_FRAMES)
		data->mlx.player.idle_frame = 0;
}
