/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_ray_column_tex.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:14:41 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:14:42 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../../includes/cub3d.h"
#include "../../../../../includes/graphical.h"

void	draw_fallback_column(t_raycol *rc, int start, int end);
int		ray_walltex_init(t_raycol *rc, int start, int end, t_walltex *wt);
void	ray_draw_tex_pixels(t_raycol *rc, t_walltex *wt, int start, int end);

// draw_tex_column
void	draw_tex_column(t_raycol *rc, int start, int end)
{
	t_walltex	wt;

	if (!ray_walltex_init(rc, start, end, &wt))
	{
		draw_fallback_column(rc, start, end);
		return ;
	}
	ray_draw_tex_pixels(rc, &wt, start, end);
}
