/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_hooks_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:18:03 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:03 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// rotates player when left or right keys are pressed
void	ft_rotate_player(t_data *data)
{
	double	old_dir_x;
	double	old_plane_x;
	double	rot;

	old_dir_x = data->mlx.player.dir_x;
	old_plane_x = data->mlx.player.plane_x;
	rot = data->mlx.player.rotation_speed;
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_LEFT))
		rotate_left(data, old_dir_x, old_plane_x, rot);
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_RIGHT))
		rotate_right(data, old_dir_x, old_plane_x, rot);
}
