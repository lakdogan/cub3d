/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zombie_buffers_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:10:41 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:10:42 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"
#include <stdlib.h>

// zombie_alloc_buffers
void	zombie_alloc_buffers(t_data *data, t_zombie *z)
{
	int	size;

	size = data->map.width * data->map.height;
	if (size <= 0)
		return ;
	z->dist = malloc(sizeof(int) * size);
	z->queue = malloc(sizeof(int) * size);
	if (!z->dist || !z->queue)
	{
		free(z->dist);
		free(z->queue);
		z->dist = NULL;
		z->queue = NULL;
		z->dist_size = 0;
		z->active = 0;
		return ;
	}
	z->dist_size = size;
}
