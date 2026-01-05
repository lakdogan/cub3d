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
	int		flag;

	printf("Getting Map Height...\n");
	fd = open_file_wrapper(filepath);
	count = 0;
	flag = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (is_map(line))
		{
			count++;
			flag = 1;
		}
		else if (flag && line[0] != '\0')
		{
			printf("bro added an empty line in the map\n");
			free(line);
			close(fd);
			exit(EXIT_FAILURE);
		}
		free(line);
		line = get_next_line(fd);
	}
	printf("Map is %d tiles high.\n", count);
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
	{
		// printf("skipping whitespace.\n");
		index++;
	}
	if (line[index] == '1' || line[index] == '0')
	{
		// printf("wall found\n");
		return (1);
	}
	return (0);
}

/**
 * 
 */
int	validate_texture_path(char *input, t_data *data)
{
	int		fd;
	char	*line;

	fd = open_file_wrapper(input);
	line = get_next_line(fd);
	protect_line(line, fd);
	while (line)
	{
		if (ft_strncmp(line, "NO ", 3) == 0)
			data->mlx.north_xpm_path = ft_strtrim(line + 3, " \n");
		else if (ft_strncmp(line, "SO ", 3) == 0)
			data->mlx.south_xpm_path = ft_strtrim(line + 3, " \n");
		else if (ft_strncmp(line, "EA ", 3) == 0)
			data->mlx.east_xpm_path = ft_strtrim(line + 3, " \n");
		else if (ft_strncmp(line, "WE ", 3) == 0)
			data->mlx.west_xpm_path = ft_strtrim(line + 3, " \n");
		else if (ft_strncmp(line, "F ", 2) == 0)
			data->mlx.floor_xpm_path = ft_strtrim(line + 2, " \n");
		else if (ft_strncmp(line, "C ", 2) == 0)
			data->mlx.sky_xpm_path = ft_strtrim(line + 2, " \n");
		free(line);
		line = get_next_line(fd);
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
	printf("Getting Map width...\n");
	while (grid[index])
	{
		length = ft_strlen(grid[index]);
		if (length > max)
			max = length;
		index++;
	}
	printf("Map is %d tiles wide.\n", max);
	return (max);
}
