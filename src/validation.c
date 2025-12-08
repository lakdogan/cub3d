#include "cub3d.h"

int validate_texture_path(char *input, t_data *data)
{
	int fd;
	char *line;

	fd = open(input, O_RDONLY);
	if (fd < 0)
		return (0);
	line = get_next_line(fd);
    if (!line)
    {
        close(fd);
        printf("file was empty\n");
        return (0);
    }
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
    return(0);
}
