/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:04 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/04 19:39:25 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * Need to load textures for mlx later
 */
// void load_textures(t_data *data)

/**
 * @note Main should be brief, handles parsing for map args
 * then we need to make sure we get proper errors printed.
 * Aside from that, we should make an "init game" function and
 * pass the argument that was parsed here. so it opens the right map.
 * 
 * @param mlx_hook hooks connect events to custom functions
 * I.E. we can have a hdnle key press or handle esc key, mouse etc.
 * 
 * @param mlx_loop your hooks are registered here and program lives
 * forever until you explicitely leave the loop.
 */
int	main(int argc, char *argv[])
{
	char *input = NULL;
	t_data	data;

	if (argc != 2)
	{
		printf("%s", "ERROR: try ./cub3d maps/test.cub\n");
		return (0); //need cleaner exit instead of this.
	}
	
	input = argv[1];

	if (!parse_input(input))
		return (0); // i should do this more cleanly by handling exit inside the function.
	
	validate_map(input, &data); //gotta finish this, but we check that map is not broken.

	//FUNCTION: initialize the game if validate map worked
	//FUNCTION: load textures
	//mlx_loop_hook forthe game loop and the data we loaded
	//start game with mlx loop.

	// if (init_window(&data))
	// 	return (1);
	// mlx_hook(data.window, 2, 1L << 0, handle_keypress, &data);
	// mlx_hook(data.window, 17, 0, handle_close, &data);
	// printf("//DEBUG: Window opened, press ESC or click X to close.\n");
	// mlx_loop(data.mlx);
	return (0);
}
