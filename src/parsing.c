/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 19:27:40 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/04 19:45:55 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * BUG: we are able to do ./cub3d maps* and it suceeds. so we need to make wrapper
 * for checking that the argument is actually .cub 
 * (Just in case user actually tries this)
 */
static int check_cub_extension(char *input)
{
    int length;

    length = ft_strlen(input);
    if (length < 4)
        return (0);
    if (ft_strncmp(input + length - 4, ".cub", 4) == 0)
        return (1);
    return(0);
}

/**
 * this is a very very simple parser to prove that I can print lines from the file.
 * it doesnt do anything basically. What we DO need is an @param s_game so we can populate
 * specific game values like textures and locations. then you render these with the raycaster.
 * 
 * @note Will need to either return this as s_game or do a nested function call. former
 * seems way neater because it would look better in the main and be easier to talk to people
 * about. without having to go DEEP into funciton calls within functions. Which is ideal.
 * 
 * @note update this for later but basically i removed GNL since i dont need to check
 * here if the file is filled proper. just need to match the input with the file name.
 * moved that logic to validate the map. so if map is found, we then go and check if 
 * the map is properly written and later add checks to make sure there are walls on all sides.
 */
int parse_input(char *input)
{
	int fd;

	if (input == NULL)
	{
		printf("%s", "No map was selected\n");
		return (0);
	}
    if (!check_cub_extension(input))
    {
        printf("Stop doing that...\n");
        return (0);
    }
	fd = open(input, O_RDONLY);
	if (fd < 0)
	{
		printf("File not found: %s\n", input);
		return (0);
	}
	printf("File found: %s\n", input);
	close(fd);
	return (1);
}

void validate_map(char *input, t_data *data)
{
	int fd;
	char *line;

	fd = open(input, O_RDONLY);
	if (fd < 0)
		return ;
	line = get_next_line(fd);
	while (line)
	{
		if (ft_strncmp(line, "NO ", 3) == 0)
			data->textures.north = ft_strtrim(line + 3, " \n");
        //else the other textures basically. 
		free(line);
		line = get_next_line(fd);
        //maybe i need to include a helper function here or separate call
        //in main to validate the map is correctly made with all walls.
    }
	close(fd);
}
