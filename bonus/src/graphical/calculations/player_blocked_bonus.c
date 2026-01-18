/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_blocked_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:18:42 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:43 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"

// player_is_zombie_blocking
static int	player_is_zombie_blocking(t_data *data, double x, double y)
{
	double	dx;
	double	dy;
	double	r;
	double	dist2;
	double	cur_dist2;

	if (!data->mlx.zombie.active)
		return (0);
	if (data->mlx.zombie.dying || data->mlx.zombie.death_done)
		return (0);
	dx = x - data->mlx.zombie.center_x;
	dy = y - data->mlx.zombie.center_y;
	r = data->mlx.player.radius + data->mlx.zombie.radius;
	dist2 = dx * dx + dy * dy;
	if (dist2 > r * r)
		return (0);
	dx = data->mlx.player.center_x - data->mlx.zombie.center_x;
	dy = data->mlx.player.center_y - data->mlx.zombie.center_y;
	cur_dist2 = dx * dx + dy * dy;
	if (dist2 < cur_dist2)
		return (1);
	return (0);
}

// player_is_blocked
int	player_is_blocked(t_data *data, double x, double y)
{
	double	r;

	r = data->mlx.player.radius;
	if (is_wall(data, x - r, y - r))
		return (1);
	if (is_wall(data, x + r, y - r))
		return (1);
	if (is_wall(data, x - r, y + r))
		return (1);
	if (is_wall(data, x + r, y + r))
		return (1);
	if (player_is_zombie_blocking(data, x, y))
		return (1);
	return (0);
}
