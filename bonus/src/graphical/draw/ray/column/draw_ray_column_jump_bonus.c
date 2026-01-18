/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_jump_bonus.c                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:15:20 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:15:20 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d_bonus.h"
#include "../../../../../includes/graphical_bonus.h"

// ray_jump_offset
int	ray_jump_offset(t_data *data, double dist)
{
	if (dist <= 0.0)
		return (0);
	return ((int)(data->mlx.player.jump_offset / dist));
}
