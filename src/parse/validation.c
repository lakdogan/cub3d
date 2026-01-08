#include "cub3d.h"
#include <fcntl.h>
#include <libft.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * count how many map lines exist. this gives us height.
 */
int	count_lines(char *filepath)
{
	int		fd;
	char	*line;
	int		count;
	int		index;

	fd = open_file_wrapper(filepath);
	index = 0;
	count = 0;
	while (index < 8)
	{
		line = get_next_line(fd);
		free(line);
		index++;
	}
	line = get_next_line(fd);
	while (line)
	{
		if (is_map(line))
			count++;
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
	else
		printf("Filepath found: %s, Loading Texture...\n", filepath);
	close (file);
	return (1);
}

char	*get_texture_path(char *line, char *prefix, int fd)
{
	char	*filepath;
	int		prefix_length;
	int		length;

	prefix_length = ft_strlen(prefix);

	if (ft_strncmp(line, prefix, prefix_length) != 0)
	{
		printf("ERROR: Corrupted Map Texture missing %s\n", prefix);
		free(line);
		close(fd);
		exit (EXIT_FAILURE);
	}
	filepath = ft_strtrim(line + prefix_length, " \n\t");
	length = ft_strlen(filepath);
	if (length < 6 || ft_strncmp(filepath + length - 6, ".xpm42", 6) != 0)
	{
		printf("ERROR: .xpm42 Extension Missing\n");
		free(filepath);
		free(line);
		close(fd);
		exit (EXIT_FAILURE);
	}
	if (!does_file_exit(filepath, fd))
	{
		free(filepath);
		free(line);
		close(fd);
		exit(EXIT_FAILURE);
	}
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


char	*get_other_paths(char *line, char *prefix, int fd)
{
	char	*filepath;
	int		prefix_length;
	int		length;

	prefix_length = ft_strlen(prefix);

	if (ft_strncmp(line, prefix, prefix_length) != 0)
	{
		free(line);
		close(fd);
		exit (EXIT_FAILURE);
	}
	filepath = ft_strtrim(line + prefix_length, " \n\t");
	length = ft_strlen(filepath);
	if (length < 6 || ft_strncmp(filepath + length - 6, ".xpm42", 6) != 0)
	{
		free(filepath);
		free(line);
		close(fd);
		exit (EXIT_FAILURE);
	}
	does_file_exit(filepath, fd);
	return (filepath);
}

// int switch_rgb_texture(char *line, char *prefix)
// {
// 	int	*result;
// 	int	length;

// 	length = ft_strlen(prefix);

// }


char	*skip_line(char *current, int fd)
{
	char	*line;

	free(current);
	line = get_next_line(fd);
	protect_line(line, fd);
	return (line);
}

int validate_other_textures(int fd, t_data *data)
{
	char	*line;

	line = get_next_line(fd);
	protect_line(line, fd);
	if (ft_strcmp(line, "\n") == 0)
		line = skip_line(line, fd);
	// if (switch_rgb_texture(line, "F "))
	// 	printf("DEBUG: RGB USED\n");
	// else
	// {
	data->mlx.floor_xpm_path = get_texture_path(line, "F ", fd);
	free(line);
	line = get_next_line(fd);
	// }
	// if (switch_rgb_texture(line, "C "))
	// 	printf("DEBUG: RGB USED\n");
	// else
	// {
	protect_line(line, fd);
	data->mlx.sky_xpm_path = get_texture_path(line, "C ", fd);
	free(line);
	// }
	return (EXIT_SUCCESS);
}

/**
 * converted this to handler for parsing the map file for textures specifically.
 */
int	validate_texture_path(char *filepath, t_data *data)
{
	int	fd;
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
