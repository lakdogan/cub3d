/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_hooks_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:18:12 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:13 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// applies mouse delta to player rotation
static void	apply_mouse_rotation(t_data *data, double dx)
{
	double	old_dir_x;
	double	old_plane_x;
	double	rot;

	if (dx == 0.0)
		return ;
	old_dir_x = data->mlx.player.dir_x;
	old_plane_x = data->mlx.player.plane_x;
	rot = dx * MOUSE_SENS;
	if (rot > 0.0)
		rotate_right(data, old_dir_x, old_plane_x, rot);
	else
		rotate_left(data, old_dir_x, old_plane_x, -rot);
}

// cursor callback for relatve mouse look
static void	mouse_cursor(double xpos, double ypos, void *param)
{
	t_data	*data;

	data = param;
	if (!data->mlx.player.mouse_locked)
		return ;
	if (!data->mlx.player.mouse_init)
	{
		data->mlx.player.mouse_x = xpos;
		data->mlx.player.mouse_y = ypos;
		data->mlx.player.mouse_init = 1;
		return ;
	}
	apply_mouse_rotation(data, xpos - data->mlx.player.mouse_x);
	data->mlx.player.mouse_x = xpos;
	data->mlx.player.mouse_y = ypos;
}

// sets up mouse hooks for camera rotation
void	init_mouse_hooks(t_data *data)
{
	mlx_set_cursor_mode(data->mlx.mlx, MLX_MOUSE_DISABLED);
	mlx_cursor_hook(data->mlx.mlx, mouse_cursor, data);
	data->mlx.player.mouse_init = 0;
	data->mlx.player.mouse_locked = 1;
}
