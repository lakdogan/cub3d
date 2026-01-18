/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_weapon_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:28 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:28 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// draw_weapon
void	draw_weapon(t_data *data)
{
	int				idx;
	mlx_texture_t	*tex;
	t_weapon_draw	wd;

	idx = weapon_frame(data);
	if (idx < 0 || idx >= WEAPON_FRAMES)
		return ;
	tex = data->mlx.weapon_tex[idx];
	if (!tex)
		return ;
	weapon_init_draw(&wd, data, tex);
	weapon_draw_pixels(&wd);
}
