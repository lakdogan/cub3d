/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:41:58 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 14:54:33 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

char	*get_texture_path(char *line, char *prefix, int fd, t_data *data)
{
	char	*filepath;
	int		prefix_length;
	int		length;

	prefix_length = ft_strlen(prefix);
	if (ft_strncmp(line, prefix, prefix_length) != 0)
		free_line_close_fd(line, fd, data);
	filepath = ft_strtrim(line + prefix_length, " \n\t");
	length = ft_strlen(filepath);
	if (length < 6 || ft_strncmp(filepath + length - 6, ".xpm42", 6) != 0)
		free_filepath_line_fd(filepath, line, fd, data);
	if (!does_file_exit(filepath, fd))
		free_filepath_line_fd(filepath, line, fd, data);
	return (filepath);
}

int	validate_wall_textures(int fd, t_data *data)
{
	char	*line;

	line = get_next_line(fd);
	protect_line(line, fd);
	data->mlx.north_xpm_path = get_texture_path(line, "NO ", fd, data);
	free(line);
	line = get_next_line(fd);
	protect_line(line, fd);
	data->mlx.south_xpm_path = get_texture_path(line, "SO ", fd, data);
	free(line);
	line = get_next_line(fd);
	protect_line(line, fd);
	data->mlx.east_xpm_path = get_texture_path(line, "EA ", fd, data);
	free(line);
	line = get_next_line(fd);
	protect_line(line, fd);
	data->mlx.west_xpm_path = get_texture_path(line, "WE ", fd, data);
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
		data->mlx.floor_colour = parse_rgb_value(line, "F ", fd, data);
	else
		data->mlx.floor_xpm_path = get_texture_path(line, "F ", fd, data);
	free(line);
	line = get_next_line(fd);
	protect_line(line, fd);
	if (switch_rgb_texture(line, "C "))
		data->mlx.ceiling_colour = parse_rgb_value(line, "C ", fd, data);
	else
		data->mlx.sky_xpm_path = get_texture_path(line, "C ", fd, data);
	free(line);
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
