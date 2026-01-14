/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:42:22 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 19:59:14 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <fcntl.h>
#include <libft.h>
#include <stdlib.h>
#include <unistd.h>

int	validate_map(t_data *data)
{
	int	x;
	int	y;

	x = 0;
	while (data->map.grid[x])
	{
		y = 0;
		while (data->map.grid[x][y])
		{
			if (data->map.grid[x][y] == '0' ||
			data->map.grid[x][y] == 'N' ||
			data->map.grid[x][y] == 'S' ||
			data->map.grid[x][y] == 'E' ||
			data->map.grid[x][y] == 'W' ||
			data->map.grid[x][y] == 'Z' ||
			data->map.grid[x][y] == '2')
			{
				if (!is_tile_enclosed(data->map.grid, x, y))
					return (EXIT_FAILURE);
			}
			y++;
		}
		x++;
	}
	return (EXIT_SUCCESS);
}

/**
 * check if top bottom left right for void tiles.
 */
int	is_tile_enclosed(char **grid, int x, int y)
{
	if (x == 0 || !grid[x - 1])
		return (EXIT_SUCCESS);
	if (!grid[x + 1])
		return (EXIT_SUCCESS);
	if (y == 0 || !grid[x][y - 1] || grid[x][y - 1] == ' ')
		return (EXIT_SUCCESS);
	if (!grid[x][y + 1] || grid [x][y + 1] == ' ')
		return (EXIT_SUCCESS);
	if (y >= (int)ft_strlen(grid[x - 1]) || grid[x - 1][y] == ' ')
		return (EXIT_SUCCESS);
	if (y >= (int)ft_strlen(grid[x + 1]) || grid[x + 1][y] == ' ')
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

int	check_tile_is_valid(t_data *data)
{
	int	x;
	int	y;

	x = 0;
	while (data->map.grid[x])
	{
		y = 0;
		while (data->map.grid[x][y])
		{
			if (data->map.grid[x][y] != '0' &&
			data->map.grid[x][y] != 'N' &&
			data->map.grid[x][y] != 'S' &&
			data->map.grid[x][y] != 'E' &&
			data->map.grid[x][y] != 'W' &&
			data->map.grid[x][y] != '2' &&
			data->map.grid[x][y] != '1' &&
			data->map.grid[x][y] != ' ' &&
			data->map.grid[x][y] != 'Z' &&
			data->map.grid[x][y] != '\t')
				return (EXIT_FAILURE);
			y++;
		}
		x++;
	}
	return (EXIT_SUCCESS);
}

void	free_line_gnl_fd(char *line, int fd)
{	
	printf("ERROR: Map Anomoly detected, exiting program...\n");
	free(line);
	free_gnl_close_fd(fd);
}

void	free_tex_exit(t_data *data)
{
	free_textures(data);
	exit(EXIT_SUCCESS);
}
