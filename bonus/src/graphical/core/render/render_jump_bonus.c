/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_jump_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:50 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:22:36 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// update_jump
void	update_jump(t_data *data)
{
	if (!data->mlx.player.jumping)
		return ;
	data->mlx.player.jump_vel -= JUMP_GRAVITY;
	data->mlx.player.jump_offset += data->mlx.player.jump_vel;
	if (data->mlx.player.jump_offset > (HEIGHT / 2))
	{
		data->mlx.player.jump_offset = (HEIGHT / 2);
		data->mlx.player.jump_vel = 0.0;
	}
	if (data->mlx.player.jump_offset <= 0.0)
	{
		data->mlx.player.jump_offset = 0.0;
		data->mlx.player.jump_vel = 0.0;
		data->mlx.player.jumping = 0;
	}
}
