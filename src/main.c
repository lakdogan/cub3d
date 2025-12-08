#include "cub3d.h"

/**
 * print the map after it was parsed.
 */
void DEBUG_print_map(t_data *data)
{
	int index;

	index = 0;

	printf("Grid Height from t_data: %d\n", data->map.height);
	printf("Grid Width from t_data: %d\n", data->map.width);
	while (data->map.grid[index])
	{
		printf("[%d] %s\n", index, data->map.grid[index]);
		index++;
	}

}

/**
 * Parsing manager, separating my code style from levant since we write at different levels.
 * Doing it this way is more natural for me and still safe.
 * 
 * @note for freeing textures, this needs to be handled when the mlx window actually exits.
 * the debug function only is called if we attempt to validate the map borders and it fails without ever opening a window.
 * otherwise i created a version that uses mlx to free the textures later on. same name withot debug in front.
 */
static int handle_arguments(int argc, char *argv[])
{
	char *filepath;

	filepath = argv[1];
	t_data data;
	check_argc(argc);
	check_argv(filepath);
	validate_texture_path(filepath, &data);
	parse_map_grid(filepath, &data);
	DEBUG_free_textures(&data);
	DEBUG_print_map(&data);

	//step through method. Sync with levant.
	printf("Tile [3][0] is: [%c]\n", data.map.grid[3][0]);
	printf("Tile [3][1] is: [%c]\n", data.map.grid[3][1]);
	printf("Tile [3][2] is: [%c]\n", data.map.grid[3][2]);
	printf("Tile [3][3] is: [%c]\n", data.map.grid[3][3]);
	printf("Tile [3][4] is: [%c]\n", data.map.grid[3][4]);
	printf("Tile [3][5] is: [%c]\n", data.map.grid[3][5]);

	int i = 0;
	int j;
	while (data.map.grid[i])
	{
		j = 0;
		while (data.map.grid[i][j])
		{
			if (data.map.grid[i][j] == 'N' ||
				data.map.grid[i][j] == 'E' ||
				data.map.grid[i][j] == 'S' ||
				data.map.grid[i][j] == 'W')
			{
				printf("Found Player start at : [%d][%d]\n", i, j);
				data.player.x = i;
				data.player.y = j;
				if (data.map.grid[i][j] == 'N')
					data.player.direction = 'N';
				else if (data.map.grid[i][j] == 'E')
					data.player.direction = 'E';
				else if (data.map.grid[i][j] == 'S')
					data.player.direction = 'S';
				else if (data.map.grid[i][j] == 'W')
					data.player.direction = 'W';
			}
			j++;
		}
		i++;
	}

	printf("Player Location X Saved as: [%f]\n", data.player.x);
	printf("Player Location Y Saved as: [%f]\n", data.player.y);
	printf("Player Direction saved as: [%c]\n", data.player.direction);



	//would have to free from t_map directly in some kind of exit wrapper via the mlx
	int index = 0;
	while (data.map.grid[index])
	{
		free(data.map.grid[index]);
		index++;
	}
	free(data.map.grid);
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
