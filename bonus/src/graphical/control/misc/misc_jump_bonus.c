/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   misc_jump_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:44 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:46 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// handle_jump
void	handle_jump(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_SPACE))
	{
		if (!data->mlx.player.jump_pressed)
		{
			data->mlx.player.jump_pressed = 1;
			if (!data->mlx.player.jumping)
			{
				data->mlx.player.jumping = 1;
				data->mlx.player.jump_vel = JUMP_VEL;
			}
		}
	}
	else
		data->mlx.player.jump_pressed = 0;
}
