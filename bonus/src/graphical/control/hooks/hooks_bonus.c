/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:18:23 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:23 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// per-frame hook for input and updates
void	ft_hook(void *param)
{
	t_data	*data;

	data = param;
	ft_rotate_player(data);
	ft_move_player(data);
	ft_mlx(data);
}
