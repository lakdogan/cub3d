/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_door_overlay_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:15 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:15 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

void	draw_door_column(t_data *data, int x);

// draw_door_overlay
void	draw_door_overlay(t_data *data)
{
	int	x;

	if (!data->mlx.door_hits)
		return ;
	x = 0;
	while (x < (int)data->mlx.world.img->width)
	{
		if (data->mlx.door_hits[x])
			draw_door_column(data, x);
		x++;
	}
}
