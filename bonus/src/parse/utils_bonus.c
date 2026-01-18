/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:42:06 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 20:11:28 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

/**
 * 
 */
void	free_textures(t_data *data)
{
	if (data->mlx.north_xpm_path)
		free(data->mlx.north_xpm_path);
	if (data->mlx.south_xpm_path)
		free(data->mlx.south_xpm_path);
	if (data->mlx.east_xpm_path)
		free(data->mlx.east_xpm_path);
	if (data->mlx.west_xpm_path)
		free(data->mlx.west_xpm_path);
	if (data->mlx.floor_xpm_path)
		free(data->mlx.floor_xpm_path);
	if (data->mlx.sky_xpm_path)
		free(data->mlx.sky_xpm_path);
}

void	free_map_grid(t_data *data)
{
	int	index;

	index = 0;
	while (data->map.grid[index])
	{
		free(data->map.grid[index]);
		index++;
	}
	free(data->map.grid);
}

/**
 * skip line wrapper, used twice to specifically
 * jump ahead exactly where the map must start.
 * we use this to help us ensure the .cub has the map
 * AFTER the textures.
 */
void	skip_lines_wrapper(int fd)
{
	int		lines_to_skip;
	char	*line;

	lines_to_skip = 0;
	while (lines_to_skip < 8)
	{
		line = get_next_line(fd);
		free(line);
		lines_to_skip++;
	}
}

char	*skip_line(char *current, int fd)
{
	char	*line;

	free(current);
	line = get_next_line(fd);
	protect_line(line, fd);
	return (line);
}

int	protect_line(char *line, int fd)
{
	if (!line)
	{
		close(fd);
		printf("ERROR: Mapfile is corrupted.\n");
		exit (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
