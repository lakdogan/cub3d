/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   misc_mouse_toggle_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:33 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:39 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// handle_mouse_toggle
void	handle_mouse_toggle(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_L))
	{
		if (!data->mlx.player.mouse_toggle)
		{
			data->mlx.player.mouse_toggle = 1;
			if (data->mlx.player.mouse_locked)
			{
				data->mlx.player.mouse_locked = 0;
				mlx_set_cursor_mode(data->mlx.mlx, MLX_MOUSE_NORMAL);
			}
			else
			{
				data->mlx.player.mouse_locked = 1;
				mlx_set_cursor_mode(data->mlx.mlx, MLX_MOUSE_DISABLED);
				data->mlx.player.mouse_init = 0;
			}
		}
	}
	else
		data->mlx.player.mouse_toggle = 0;
}
