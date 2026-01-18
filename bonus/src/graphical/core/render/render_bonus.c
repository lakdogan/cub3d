/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:37 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:37 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// render_frame
void	render_frame(t_data *data)
{
	clear_image(data);
	update_jump(data);
	update_doors(data);
	update_zombie(data);
	draw_img_ray(data);
	draw_zombie_sprite(data);
	draw_weapon(data);
	update_weapon_swing(data);
	update_weapon_idle(data);
	draw_minimap(data);
	draw_player(data);
	draw_zombie_minimap(data);
}
