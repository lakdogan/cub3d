#include "cub3d.h"
#include <fcntl.h>
#include <libft.h>
#include <stdlib.h>
#include <unistd.h>

/**
 * count how many map lines exist. this gives us height.
 */
int count_lines(char *filepath)
{
    int fd;
    char *line;
    int count;

    printf("Getting Map Height...\n");

    fd = open_file_wrapper(filepath);
    count = 0;
    line = get_next_line(fd);
    while(line)
    {
        if (is_map(line))
            count++;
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
int is_map(char *line)
{
	int index;

	if (!line || !line[0])
	{
		printf("debug line issue: %s\n", line);
		return (0);
	}
	index = 0;
	while (line[index] == ' ')
	{
		printf("skipping whitespace.\n");
		index++;
	}
	if (line[index] == '1' || line[index] == '0')
	{
		printf("wall found\n");
		return (1);
	}
	return (0);
}

/**
 * 
 */
int validate_texture_path(char *input, t_data *data)
{
	int fd;
	char *line;

	fd = open_file_wrapper(input);
	line = get_next_line(fd);
    protect_line(line, fd);
	while (line)
	{
		if (ft_strncmp(line, "NO ", 3) == 0)
			data->textures.north = ft_strtrim(line + 3, " \n");
        else if (ft_strncmp(line, "SO ", 3) == 0)
            data->textures.south = ft_strtrim(line + 3, " \n");
        else if (ft_strncmp(line, "EA ", 3) == 0)
            data->textures.east= ft_strtrim(line + 3, " \n");
        else if (ft_strncmp(line, "WE ", 3) == 0)
            data->textures.west = ft_strtrim(line + 3, " \n");
        else if (ft_strncmp(line, "F ", 2) == 0)
            data->textures.floor = ft_strtrim(line + 2, " \n");
        else if (ft_strncmp(line, "C ", 2) == 0)
            data->textures.ceiling = ft_strtrim(line + 2, " \n");
		free(line);
		line = get_next_line(fd);
    }
	close(fd);
    return(EXIT_SUCCESS);
}

