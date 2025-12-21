/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:04 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/21 14:19:08 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(void)
{
	t_data	data;
	char	*grid[] = {"111111", "100011", "111001", "1W1001", "111111", NULL};

	data.map.grid = grid;
	data.map.height = 5;
	data.map.width = 6;
	mlx_start(&data);
	return (EXIT_SUCCESS);
}
