
#include "cub3d.h"
#include <fcntl.h>
#include <libft.h>
#include <stdio.h>
#include <unistd.h>

/*
 * Check that the argument ends with .cub.
 */
static int check_cub_extension(t_data *data)
{
	int	length;

	length = ft_strlen(data->map_path_string);
	if (length < 4)
		return (0);
	if (ft_strncmp(data->map_path_string + length - 4, ".cub", 4) == 0)
		return (1);
	return (0);
}

int	parse_map_path_string(t_data *data)
{
	int fd;

	if (data->map_path_string == NULL)
	{
		printf("%s", "No map was selected\n");
		return (0);
	}
	if (!check_cub_extension(data))
	{
		printf("Stop doing that...\n");
		return (0);
	}
	fd = open(data->map_path_string, O_RDONLY);
	if (fd < 0)
	{
		printf("File not found: %s\n", data->map_path_string);
		return (0);
	}
	printf("File found: %s\n", data->map_path_string);
	close(fd);
	return (1);
}

