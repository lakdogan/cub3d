/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   misc_hooks_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:18:18 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:18:19 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// ft_mlx
void	ft_mlx(t_data *data)
{
	handle_exit(data);
	handle_mouse_toggle(data);
	handle_jump(data);
	handle_swing(data);
	handle_door(data);
}
