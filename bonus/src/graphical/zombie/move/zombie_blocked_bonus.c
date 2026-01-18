/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_blocked_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:11:07 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:11:08 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_blocked
int	zombie_blocked(t_data *data, t_zombie *z, double x, double y)
{
	double	r;

	r = z->radius;
	if (is_wall(data, x - r, y - r))
		return (1);
	if (is_wall(data, x + r, y - r))
		return (1);
	if (is_wall(data, x - r, y + r))
		return (1);
	if (is_wall(data, x + r, y + r))
		return (1);
	return (0);
}
