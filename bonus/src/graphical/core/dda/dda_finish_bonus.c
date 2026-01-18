/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda_finish_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:16 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:16 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// ray_finish
double	ray_finish(t_raycol *rc, t_ray *r)
{
	rc->side = r->side;
	rc->map_x = r->map_x;
	rc->map_y = r->map_y;
	return (ray_dist(r));
}
