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
int handle_arguments(int argc, char *argv[])
{
	char *filepath;

	filepath = argv[1];
	t_data data;
	check_argc(argc);
	check_argv(filepath);
	validate_texture_path(filepath, &data);
	parse_map_grid(filepath, &data);
	if (find_player(&data) != 1)
	{
		DEBUG_free_textures(&data);
		DEBUG_free_map_grid(&data);
	}
	else //only for testing, needs to be called at program exit. for both.
	{
		DEBUG_free_textures(&data);
		DEBUG_free_map_grid(&data);
	}


	// DEBUG_print_map(&data);
	// DEBUG_print_data_structs(&data);

	return (1);
}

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


/**
 * @note simplified function call. remove main here before merging.
 */
// int main(int argc, char *argv[])
// {
// 	handle_arguments(argc, argv);

// 	return (0);
// }

/**
 * @todo No player found on map @note Completed by accident?
 * @todo Too many players on map @note completed
 * @todo Map is empty
 * @todo Invalid map character, not 0 1 ' ' or NESW.
 * @todo Missing NO SO EA WE F C
 * @todo Duplicate NO SO EA WE F C
 * @todo Texture file doesnt exist.
 * @todo File is empty.
 * @todo Map is not enclosed
 * @todo Make sure texture is not added after the map. 
 * @todo Map is too early in file
 * @todo tabs + spaces in maps
 * @todo multiple blank lines in between map texture
 * @todo Map has no walkable tiles, and only spaces.
 * @todo Line says NO with nothing after, etc...
 */

//  if map line 1 is not all 1s and last line is not all 1s. 
//  also if 1.0 does not equal 1 and if end length -1 not 1 then map not closed.
//  would still need to check for tabs and spaces i guess here.

//  if map grid isnt 1, 0 or space. nuke it.
//  if lines in beginning are NOT NO SO EA WE F C, then there is a problem
//  if SO count etc > 1 nuke it.
//  as we go through the lines. if there are spaces in middle somwhere, nuke it. 
//  unless pos -1 and pos +1 is wall. IF SO, save them
//  because we need to store temp grids to make sure that the top and bottom line from that pos is enclosed.
