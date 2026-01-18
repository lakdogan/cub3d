/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_door_overlay_slice_bonus.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:19 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:20 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// door_slice_end
int	door_slice_end(t_data *data, t_raycol *rc, int start, int end)
{
	double	offset;
	int		height;
	int		cut;

	offset = door_offset(data, rc->map_x, rc->map_y);
	if (offset >= 1.0)
		return (start - 1);
	height = end - start + 1;
	cut = (int)((double)height * (1.0 - offset));
	if (cut <= 0)
		return (start - 1);
	return (start + cut - 1);
}
