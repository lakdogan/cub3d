#include "cub3d.h"

/**
 * this is a very very simple parser to prove that I can print lines from the file.
 * it doesnt do anything basically. What we DO need is an @param s_game so we can populate
 * specific game values like textures and locations. then you render these with the raycaster.
 * 
 * @note Will need to either return this as s_game or do a nested function call. former
 * seems way neater because it would look better in the main and be easier to talk to people
 * about. without having to go DEEP into funciton calls within functions. Which is ideal.
 * 
 * @note update this for later but basically i removed GNL since i dont need to check
 * here if the file is filled proper. just need to match the argv[] with the file name.
 * moved that logic to validate the map. so if map is found, we then go and check if 
 * the map is properly written and later add checks to make sure there are walls on all sides.
 */
int check_argv(char *filepath)
{
	int fd;

	filepath_wrapper(filepath);
	extension_wrapper(filepath);
	fd = open_file_wrapper(filepath);
	close(fd);
	return (1);
}


int check_argc(int argc)
{
	if (argc != 2)
	{
		printf("%s", "ERROR: Invalid argument count. \n");
		exit (EXIT_FAILURE);
	}
	return (1);
}

/**
 * BUG: we are able to do ./cub3d maps* and it suceeds. so we need to make wrapper
 * for checking that the argument is actually .cub 
 * (Just in case user actually tries this)
 */
int check_cub_extension(char *filepath)
{
    int length;

    length = ft_strlen(filepath);
    if (length < 4)
        return (0);
    if (ft_strncmp(filepath + length - 4, ".cub", 4) == 0)
        return (1);
    return(0);
}


/**
 * get the longest line length for width for grid population
 */
int get_max_width(char **grid)
{
    int max;
    int length;
    int index;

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

/**
 * count number of valid lines.
 * make an array fo the grid
 * read the file and store the map lines.
 * get width and height. helper functions?
 */
void parse_map_grid(char *filepath, t_data *data)
{
	int fd;
	char *line;
	int index;

	data->map.height =count_lines(filepath);
	data->map.grid = malloc(sizeof(char *) * (data->map.height + 1));
	fd = open_file_wrapper(filepath);
	index = 0;
	line = get_next_line(fd);
	while (line)
	{
		if (is_map(line))
		{
			data->map.grid[index] = ft_strtrim(line, "\n");
			index++;
		}
		free(line);
		line = get_next_line(fd);
	}
	data->map.grid[index] = NULL;
	close(fd);
	data->map.width = get_max_width(data->map.grid);

}

