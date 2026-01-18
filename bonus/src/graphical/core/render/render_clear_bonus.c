/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_clear_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:16:54 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:16:55 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// clear_image
void	clear_image(t_data *data)
{
	uint32_t	i;
	uint32_t	*buf;
	uint32_t	color;

	color = ft_pixel(255, 0, 0, 0);
	buf = (uint32_t *)data->mlx.minimap.img->pixels;
	i = 0;
	while (i < data->mlx.minimap.img->width * data->mlx.minimap.img->height)
		buf[i++] = color;
}
