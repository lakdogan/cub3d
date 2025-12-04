/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:04 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/04 16:26:12 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "libft.h"

/**
 * start basic hook, takes key inputs function
 * otherwse we have a basic handle keypress hook initiated.
 * hooks init the env, the loop is created til  close or keypress happens
 * then it calls appropriate function.
 */
int	main(void)
{
	t_data	data;

	if (init_window(&data))
		return (1);
	mlx_hook(data.window, 2, 1L << 0, handle_keypress, &data);
	mlx_hook(data.window, 17, 0, handle_close, &data);
	printf("//DEBUG: Window opened, press ESC or click X to close.\n");
	mlx_loop(data.mlx);
	return (0);
}
