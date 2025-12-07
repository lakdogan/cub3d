/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:04 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/07 12:36:24 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// ---- TODO: DELETE LIBFT_OLD AND REPLACE WITH LIBFT IN THE END OF THE PROJECT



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
	t_data	data;
	
	mlx_start(&data);
	// short-circuit evaluation the functions execute from left to right but in this case from top to bottom
	if (init_data(&data, argc, argv) == ERROR 
	|| validation(&data) == ERROR 
	|| !parse_map_path_string(&data)
	|| 	validate_map(&data) //gotta finish this, but we check that map is not broken.
	) // validation of argc, when error case then it will send an error msg depending on the validation error type, also it will increment the validation case by one and return so we can call the validation for map and it will pass the first if & else if cases
		return (EXIT_FAILURE);
 // i should do this more cleanly by handling exit inside the function.
	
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
	return (EXIT_SUCCESS);
}
