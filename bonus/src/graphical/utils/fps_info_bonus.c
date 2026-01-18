/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fps_info_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:49 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:49 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <stdio.h>

// prints fps once per second to stdout
void	get_fps_info(void)
{
	static double	last_time = 0;
	static int		frame_count = 0;
	double			current_time;

	current_time = mlx_get_time();
	frame_count++;
	if (current_time - last_time >= 1.0)
	{
		printf("FPS: %d\n", frame_count);
		frame_count = 0;
		last_time = current_time;
	}
}
