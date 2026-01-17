/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_try_move.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:18:28 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:29 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d.h"
#include "../../../includes/graphical.h"

// try_move
void	try_move(t_data *data, double next_x, double next_y)
{
	double	cur_x;
	double	cur_y;

	cur_x = data->mlx.player.center_x;
	cur_y = data->mlx.player.center_y;
	if (!player_is_blocked(data, next_x, cur_y))
		data->mlx.player.center_x = next_x;
	if (!player_is_blocked(data, cur_x, next_y))
		data->mlx.player.center_y = next_y;
}
