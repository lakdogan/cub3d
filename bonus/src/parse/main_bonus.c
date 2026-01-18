/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:41:25 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 20:17:27 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

int	main(int argc, char **argv)
{
	t_data	data;

	handle_arguments(argc, argv, &data);
	if (mlx_start(&data) == ERROR)
		return (1);
	free_textures(&data);
	free_map_grid(&data);
	return (0);
}
