#include "cub3d.h"


// parse_map_grid(char *filepath, t_data *data)
// {
// 	int fd;
// 	char *line;
// 	int index;
// }



/**
 * BUG: we are able to do ./cub3d maps* and it suceeds. so we need to make wrapper
 * for checking that the argument is actually .cub 
 * (Just in case user actually tries this)
 */
static int check_cub_extension(char *filepath)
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

	if (filepath == NULL)
	{
		printf("ERROR: No map was selected\n");
		exit (EXIT_FAILURE);
	}
    if (!check_cub_extension(filepath))
    {
        printf("ERROR: file not found or missing .cub extension.\n");
        exit (EXIT_FAILURE);
    }
	fd = open(filepath, O_RDONLY);
	if (fd < 0)
	{
		printf("ERROR: File not found, %s\n", filepath);
		exit (EXIT_FAILURE);
	}
	printf("SUCCESS: matching file found, %s\n", filepath);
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
 * 
 */
static int handle_arguments(int argc, char *argv[])
{
	char *filepath;

	filepath = argv[1];
	t_data data;
	check_argc(argc);
	check_argv(filepath);
	validate_texture_path(filepath, &data);
	// parse_map_grid(filepath, &data);
	DEBUG_free_textures(&data);
	return (1);
}

/**
 * @note Main should be brief, handles parsing for map args
 * then we need to make sure we get proper errors printed.
 * Aside from that, we should make an "init game" function and
 * pass the argument that was parsed here. so it opens the right map.
 * 
 * @param mlx_hook hooks connect events to custom functions
 * I.E. we can have a hdnle key press or handle esc key, mouse etc.
 * 
 * @param mlx_loop your hooks are registered here and program lives
 * forever until you explicitely leave the loop.
 */
int main(int argc, char *argv[])
{
	handle_arguments(argc, argv);

	return (0);
}
