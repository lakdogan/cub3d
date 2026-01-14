/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:41:44 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 20:00:06 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <fcntl.h>
#include <libft.h>
#include <stdio.h>
#include <unistd.h>

/**
 * set data to 0 so we dont free garbage values on failure
 * validate argc and argv
 * load map grid
 * print it for fun
 * check the spawn count
 * if it fails we free and exit.
 */
int	handle_arguments(int argc, char *argv[], t_data *data)
{
	char	*filepath;
	int		spawn_count;

	filepath = argv[1];
	ft_memset(data, 0, sizeof(t_data));
	check_argc(argc);
	check_argv(filepath);
	validate_texture_path(filepath, data);
	parse_map_grid(filepath, data);
	spawn_count = find_player(data);
	if (validate_map(data) == EXIT_FAILURE
		|| check_tile_is_valid(data) == EXIT_FAILURE
		|| spawn_count != 1)
		free_mlx_data(data);
	return (EXIT_SUCCESS);
}

/**
 * for checking that the argument is actually .cub 
 * (Just in case user actually tries this)
 */
int	check_cub_extension(char *filepath)
{
	int	length;

	length = ft_strlen(filepath);
	if (length < 4)
		return (0);
	if (ft_strncmp(filepath + length - 4, ".cub", 4) == 0)
		return (1);
	return (EXIT_SUCCESS);
}

/**
 * edge case for tabs. Hard coded spaces inserted
 * so map ligns up correctly
 */
char	*insert_spaces(char *line)
{
	char	*trim;
	char	*expand;
	int		i;
	int		j;

	trim = ft_strtrim(line, "\n");
	expand = malloc(ft_strlen(trim) + (tab_count(trim) * 3) + 1);
	i = 0;
	j = 0;
	while (trim[i])
	{
		if (trim[i] == '\t')
		{
			expand[j++] = ' ';
			expand[j++] = ' ';
			expand[j++] = ' ';
			expand[j++] = ' ';
		}
		else
			expand[j++] = trim[i];
		i++;
	}
	expand[j] = '\0';
	free(trim);
	return (expand);
}

/**
 * Graphic portion needs us to flood fill the maps 
 * uninitialized parts with spces to match the length.
 */
void	fill_spaces(t_data *data)
{
	char	*fill;
	int		index;
	int		length;

	index = 0;
	while (data->map.grid[index])
	{
		length = ft_strlen(data->map.grid[index]);
		if (length < data->map.width)
		{
			fill = malloc(data->map.width + 1);
			ft_memcpy(fill, data->map.grid[index], length);
			ft_memset(fill + length, ' ', data->map.width - length);
			fill[data->map.width] = '\0';
			free(data->map.grid[index]);
			data->map.grid[index] = fill;
		}
		index++;
	}
}

/**
 * count number of valid lines.
 * make an array fo the grid
 * read the file and store the map lines.
 * get width and height. helper functions?
 */
void	parse_map_grid(char *filepath, t_data *data)
{
	int		fd;
	char	*line;
	int		index;

	index = 0;
	data->map.height = get_map_height(filepath);
	if (data->map.height == -1)
		free_tex_exit(data);
	data->map.grid = malloc(sizeof(char *) * (data->map.height + 1));
	fd = open_file_wrapper(filepath);
	skip_lines_wrapper(fd);
	line = get_next_line(fd);
	while (line)
	{
		if (is_map(line))
			data->map.grid[index++] = insert_spaces(line);
		free(line);
		line = get_next_line(fd);
	}
	data->map.grid[index] = NULL;
	close(fd);
	data->map.width = get_map_width(data->map.grid);
	fill_spaces(data);
}
