/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   misc_exit_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:17:51 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:17:51 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../../includes/cub3d_bonus.h"
#include "../../../../includes/graphical_bonus.h"

// handle_exit
void	handle_exit(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_ESCAPE))
		mlx_close_window(data->mlx.mlx);
}
