#include "cub3d.h"
#include <fcntl.h>
#include <libft.h>
#include <stdio.h>
#include <unistd.h>

/**
 * check if top bottom left right for void tiles.
 */
int	validate_tile(char **grid, int x, int y)
{
	if (x == 0 || !grid[x - 1])
	{
		printf("tile [%d][%d] is exposed to the void\n", x, y);
		return (0);
	}
	if (!grid[x + 1])
	{
		printf("tile [%d][%d] is exposed to the void\n", x, y);
		return (0);
	}
	if (y == 0 || !grid[x][y - 1] || grid[x][y - 1] == ' ')
	{
		printf("tile [%d][%d] is exposed to the void\n", x, y);
		return (0);
	}
	if (!grid[x][y + 1] || grid [x][y + 1] == ' ')
	{
		printf("tile [%d][%d] is exposed to the void\n", x, y);
		return (0);
	}
	if (y >= (int)ft_strlen(grid[x - 1]) || grid[x - 1][y] == ' ')
	{
		printf("tile [%d][%d] is exposed to the void\n", x, y);
		return (0);
	}
	if (y >= (int)ft_strlen(grid[x + 1]) || grid[x + 1][y] == ' ')
	{
		printf("tile [%d][%d] is exposed to the void\n", x, y);
		return (0);
	}
	return (EXIT_SUCCESS);
}

int	validate_map(t_data *data)
{
	int	x;
	int	y;

	x = 0;
	while (data->map.grid[x])
	{
		y = 0;
		while (data->map.grid[x][y])
		{
			if (data->map.grid[x][y] == '0' ||
			data->map.grid[x][y] == 'N' ||
			data->map.grid[x][y] == 'S' ||
			data->map.grid[x][y] == 'E' ||
			data->map.grid[x][y] == 'W' ||
			data->map.grid[x][y] == 'Z' ||
			data->map.grid[x][y] == '2')
			{
				if (!validate_tile(data->map.grid, x, y))
					return (EXIT_FAILURE);
			}
			y++;
		}
		x++;
	}
	return (EXIT_SUCCESS);
}


int	validate_map2(t_data *data)
{
	int	x;
	int	y;

	x = 0;
	while (data->map.grid[x])
	{
		y = 0;
		while (data->map.grid[x][y])
		{
			if (data->map.grid[x][y] != '0' &&
			data->map.grid[x][y] != 'N' &&
			data->map.grid[x][y] != 'S' &&
			data->map.grid[x][y] != 'E' &&
			data->map.grid[x][y] != 'W' &&
			data->map.grid[x][y] != '2' &&
			data->map.grid[x][y] != '1' &&
			data->map.grid[x][y] != ' ' &&
			data->map.grid[x][y] != 'Z' &&
			data->map.grid[x][y] != '\t')
			{
				printf("invalid character %c on tile [%d][%d]\n", data->map.grid[x][y], x, y);
				return (EXIT_FAILURE);
			}
			y++;
		}
		x++;
	}
	return (EXIT_SUCCESS);
}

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
	print_map(data);
	spawn_count = find_player(data);
	validate_map(data);
	validate_map2(data);
	if (spawn_count != 1)
	{
		free_textures(data);
		free_map_grid(data);
		exit(EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	check_argv(char *filepath)
{
	int	fd;

	filepath_wrapper(filepath);
	extension_wrapper(filepath);
	fd = open_file_wrapper(filepath);
	close(fd);
	return (EXIT_SUCCESS);
}

int	check_argc(int argc)
{
	if (argc != 2)
	{
		printf("%s", "ERROR: Invalid argument count. \n");
		exit (EXIT_FAILURE);
	}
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
char *insert_spaces(char *str)
{
	int tabs;
	int length;
	int index;
	int temp;

	index = 0;
	tabs = 0;
	// loop thru string and count tabs
	while (str[index] == '\t')
		tabs++;
	// length = ft_strlen()
	// calculate len of string and add te tab count x 3
	//malloc this size plus 1
	//protect malloc
	//make temp have four tabs hard coded.
	// null term and return the result
	while (str[index] == '\t')
	{
		if (str[index] == '\t')
		{
			str[index] = ' ';
		}
		index++;
	}
	return (str);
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

	data->map.height = count_lines(filepath);
	data->map.grid = malloc(sizeof(char *) * (data->map.height + 1));
	fd = open_file_wrapper(filepath);
	index = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (is_map(line))
		{
			// replace  with spaces needs to be done.
			data->map.grid[index] = insert_spaces(line);
			index++;
		}
		free(line);
		line = get_next_line(fd);
	}
	data->map.grid[index] = NULL;
	close(fd);
	data->map.width = get_map_width(data->map.grid);
}
