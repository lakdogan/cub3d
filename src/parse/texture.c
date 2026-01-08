/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:41:58 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/08 17:34:00 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

char	*get_texture_path(char *line, char *prefix, int fd)
{
	char	*filepath;
	int		prefix_length;
	int		length;

	prefix_length = ft_strlen(prefix);
	if (ft_strncmp(line, prefix, prefix_length) != 0)
		free_line_close_fd(line, fd);
	filepath = ft_strtrim(line + prefix_length, " \n\t");
	length = ft_strlen(filepath);
	if (length < 6 || ft_strncmp(filepath + length - 6, ".xpm42", 6) != 0)
		free_filepath_line_fd(filepath, line, fd);
	if (!does_file_exit(filepath, fd))
		free_filepath_line_fd(filepath, line, fd);
	return (filepath);
}

int	validate_wall_textures(int fd, t_data *data)
{
	char	*line;

	line = get_next_line(fd);
	protect_line(line, fd);
	data->mlx.north_xpm_path = get_texture_path(line, "NO ", fd);
	free(line);
	line = get_next_line(fd);
	protect_line(line, fd);
	data->mlx.south_xpm_path = get_texture_path(line, "SO ", fd);
	free(line);
	line = get_next_line(fd);
	protect_line(line, fd);
	data->mlx.east_xpm_path = get_texture_path(line, "EA ", fd);
	free(line);
	line = get_next_line(fd);
	protect_line(line, fd);
	data->mlx.west_xpm_path = get_texture_path(line, "WE ", fd);
	free(line);
	return (EXIT_SUCCESS);
}

int	validate_other_textures(int fd, t_data *data)
{
	char	*line;

	line = get_next_line(fd);
	protect_line(line, fd);
	if (ft_strcmp(line, "\n") == 0)
		line = skip_line(line, fd);
	if (switch_rgb_texture(line, "F "))
		printf("DEBUG: RGB USED\n");
	else
	{
		data->mlx.floor_xpm_path = get_texture_path(line, "F ", fd);
		free(line);
		line = get_next_line(fd);
	}
	if (switch_rgb_texture(line, "C "))
		printf("DEBUG: RGB USED\n");
	else
	{
		protect_line(line, fd);
		data->mlx.sky_xpm_path = get_texture_path(line, "C ", fd);
		free(line);
	}
	return (EXIT_SUCCESS);
}

/**
 * converted this to handler for parsing the map file for textures specifically.
 */
int	validate_texture_path(char *filepath, t_data *data)
{
	int		fd;
	char	*line;

	fd = open_file_wrapper(filepath);
	validate_wall_textures(fd, data);
	validate_other_textures(fd, data);
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		free(line);
	}
	close(fd);
	return (EXIT_SUCCESS);
}
