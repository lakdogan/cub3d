/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   digital_differential_analyzer.c                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:06 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:07 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

// cast_ray_dda
double	cast_ray_dda(t_data *data, t_raycol *rc)
{
	t_ray	r;

	rc->door_count = 0;
	ray_init(data, &r, rc->ray_dir_x, rc->ray_dir_y);
	while (!r.hit)
	{
		if (ray_step_cell(data, rc, &r) < 0)
			return (-1.0);
	}
	return (ray_finish(rc, &r));
}
