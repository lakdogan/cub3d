/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:59:37 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/08 16:59:38 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// /**
//  * 
//  */
// void	free_textures(t_data *data)
// {
// 	if (data->mlx.north_xpm_path)
// 		free(data->mlx.north_xpm_path);
// 	if (data->mlx.south_xpm_path)
// 		free(data->mlx.south_xpm_path);
// 	if (data->mlx.east_xpm_path)
// 		free(data->mlx.east_xpm_path);
// 	if (data->mlx.west_xpm_path)
// 		free(data->mlx.west_xpm_path);
// 	if (data->mlx.floor_xpm_path)
// 		free(data->mlx.floor_xpm_path);
// 	if (data->mlx.sky_xpm_path)
// 		free(data->mlx.sky_xpm_path);
// }

// void	free_map_grid(t_data *data)
// {
// 	int	index;

// 	index = 0;
// 	while (data->map.grid[index])
// 	{
// 		free(data->map.grid[index]);
// 		index++;
// 	}
// 	free(data->map.grid);
// }

// /**
//  * print the map after it was parsed.
//  */
// void	print_map(t_data *data)
// {
// 	int	index;

// 	index = 0;
// 	printf("Height: %d\n", data->map.height);
// 	printf("Width: %d\n", data->map.width);
// 	while (data->map.grid[index])
// 	{
// 		printf("[%d] %s\n", index, data->map.grid[index]);
// 		index++;
// 	}
// }

// char	*skip_line(char *current, int fd)
// {
// 	char	*line;

// 	free(current);
// 	line = get_next_line(fd);
// 	protect_line(line, fd);
// 	return (line);
// }

// int	protect_line(char *line, int fd)
// {
// 	if (!line)
// 	{
// 		close(fd);
// 		printf("ERROR: Mapfile is corrupted.\n");
// 		exit (EXIT_FAILURE);
// 	}
// 	return (EXIT_SUCCESS);
// }
