/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:04 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/04 18:50:46 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include "libft.h"

/**
 * this is a very very simple parser to prove that I can print lines from the file.
 * it doesnt do anything basically. What we DO need is an @param s_game so we can populate
 * specific game values like textures and locations. then you render these with the raycaster.
 * 
 * @note Will need to either return this as s_game or do a nested function call. former
 * seems way neater because it would look better in the main and be easier to talk to people
 * about. without having to go DEEP into funciton calls within functions. Which is ideal.
 */
void parse_input(char *input)
{
	int fd;
	char *line;

	if (input == NULL)
	{
		printf("%s", "Map not selected\n");
		return ;
	}
	
	fd = open(input, O_RDONLY);
	if (fd < 0)
	{
		/**
		 * Debug Print
		 */
		printf("File not found: %s\n", input);
		return ;
	}

	/**
	 * Debug Print
	 */
	printf("File opened, fd: %d\n", fd);

	line = get_next_line(fd);

	/**
	 * Debug. This one shows us every line. can be expanded to store those lines
	 * in a place that matters. but for now I can verify that the file is properly reading.
	 */
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
}

void validate_map(char * input, t_data *data)
{
	
}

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
		// return (0);
	}
	else
		input = argv[1];
	parse_input(input);
	validate_map(input, &data);
	//validate the map. if the map is broken then we exit here.
	//if validate map is good, we load the textures, map and player start.

	printf("North: %s\n", data.textures.north);


	

	
	
	// if (init_window(&data))
	// 	return (1);
	// mlx_hook(data.window, 2, 1L << 0, handle_keypress, &data);
	// mlx_hook(data.window, 17, 0, handle_close, &data);
	// printf("//DEBUG: Window opened, press ESC or click X to close.\n");
	// mlx_loop(data.mlx);
	return (0);
}
