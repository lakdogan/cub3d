/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation_utils_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:42:15 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 19:48:01 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

/**
 * count how many map lines exist. this gives us height.
 */
int	get_map_height(char *filepath)
{
	int		fd;
	char	*line;
	int		count;
	int		index;

	fd = open_file_wrapper(filepath);
	index = 0;
	count = 0;
	skip_lines_wrapper(fd);
	line = get_next_line(fd);
	while (line)
	{
		if (is_map(line))
			count++;
		else
		{
			free_line_gnl_fd(line, fd);
			return (-1);
		}
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (count);
}

/**
 * validate in the file if the line is a map line or not.
 * all maps need to start with 1 0 or space. OR a spawn which
 * i havent gotten to yet @todo
 */
int	is_map(char *line)
{
	int	index;

	if (!line || !line[0])
	{
		printf("debug line issue: %s\n", line);
		return (0);
	}
	index = 0;
	while (line[index] == ' ' || line[index] == '\t')
		index++;
	if (line[index] == '1' || line[index] == '0')
		return (1);
	return (0);
}

int	does_file_exit(char *filepath, int fd)
{
	int	file;

	if (!filepath)
		return (0);
	file = open(filepath, O_RDONLY);
	if (file < 0)
	{
		printf("Filepath cannot be found: %s\n", filepath);
		close(fd);
		return (0);
	}
	close (file);
	return (1);
}

/**
 * get the longest line length for width for grid population
 */
int	get_map_width(char **grid)
{
	int	max;
	int	length;
	int	index;

	max = 0;
	index = 0;
	while (grid[index])
	{
		length = ft_strlen(grid[index]);
		if (length > max)
			max = length;
		index++;
	}
	return (max);
}

int	tab_count(char *str)
{
	int	index;
	int	count;

	index = 0;
	count = 0;
	while (str[index])
	{
		if (str[index] == '\t')
			count++;
		index++;
	}
	return (count);
}
