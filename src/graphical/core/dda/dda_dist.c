/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_dist.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:20 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:21 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d.h"
#include "../../../../includes/graphical.h"

// ray_dist
double	ray_dist(t_ray *r)
{
	if (r->side == 0)
		return (r->side_x - r->delta_x);
	return (r->side_y - r->delta_y);
}
