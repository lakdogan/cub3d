/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_draw_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:36 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:37 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// draw_zombie_sprite
void	draw_zombie_sprite(t_data *data)
{
	t_zombie_draw	dr;

	dr.data = data;
	dr.z = &data->mlx.zombie;
	if (!dr.z->active || !data->mlx.player.already_initialized)
		return ;
	if (!data->mlx.zbuffer)
		return ;
	if (!zombie_draw_pick_texture(&dr))
		return ;
	if (!zombie_draw_project(&dr))
		return ;
	if (!zombie_draw_size(&dr))
		return ;
	zombie_draw_offsets(&dr);
	zombie_draw_limits(&dr);
	zombie_draw_stripes(&dr);
}
