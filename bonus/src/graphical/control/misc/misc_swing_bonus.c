/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   misc_swing_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:29 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:30 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// handle_swing
void	handle_swing(t_data *data)
{
	if (mlx_is_mouse_down(data->mlx.mlx, MLX_MOUSE_BUTTON_LEFT))
	{
		if (!data->mlx.player.swing_pressed)
		{
			data->mlx.player.swing_pressed = 1;
			if (!data->mlx.player.swinging)
			{
				data->mlx.player.swinging = 1;
				data->mlx.player.swing_frame = 0;
			}
			zombie_try_hit(data);
		}
	}
	else
		data->mlx.player.swing_pressed = 0;
}
