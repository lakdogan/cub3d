/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 19:27:40 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/04 22:50:10 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * BUG: we are able to do ./cub3d maps* and it suceeds. so we need to make wrapper
 * for checking that the argument is actually .cub 
 * (Just in case user actually tries this)
 */
static int check_cub_extension(t_data *data)
{
    int length;

    length = ft_strlen(data->map_path_string);
    if (length < 4)
        return (0);
    if (ft_strncmp(data->map_path_string + length - 4, ".cub", 4) == 0)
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
int parse_map_path_string(t_data *data)
{
	int fd;

	if (data->map_path_string == NULL)
	{
		printf("%s", "No map was selected\n");
		return (0);
	}
    if (!check_cub_extension(data))
    {
        printf("Stop doing that...\n");
        return (0);
    }
	fd = open(data->map_path_string, O_RDONLY);
	if (fd < 0)
	{
		printf("File not found: %s\n", data->map_path_string);
		return (0);
	}
	printf("File found: %s\n", data->map_path_string);
	close(fd);
	return (1);
}


