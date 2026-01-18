/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_draw_stripes_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:25 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:26 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// zombie_draw_stripes
void	zombie_draw_stripes(t_zombie_draw *dr)
{
	int	stripe;

	stripe = dr->start_x;
	while (stripe < dr->end_x)
	{
		if (stripe >= 0 && stripe < WIDTH
			&& dr->transform_y < dr->data->mlx.zbuffer[stripe])
			zombie_draw_column(dr, stripe);
		stripe++;
	}
}
