#include "cub3d.h"

/**
 * prints validation errors
 */
// void	print_error(t_data *data)
// {
// 	if (data->error == INVALID_ARGUMENT_COUNT)
// 		ft_printf("ERROR: Invalid argument count\n");
// 	if (data->error == INVALID_PATH)
// 		ft_printf("ERROR: This path is invalid\n");
// 	if (data->error == INVALID_MAP)
// 		ft_printf("ERROR: Map is invalid/broken\n");
// }

/**
 * If using with mlx, you would free this with mlx_destroy_image(data->mlx, data->textures.north);
 */
void DEBUG_free_textures(t_data *data)
{
	if (data->textures.north)
		free(data->textures.north);
	if (data->textures.south)
		free(data->textures.south);
	if (data->textures.east)
		free(data->textures.east);
	if (data->textures.west)
		free(data->textures.west);
	if (data->textures.floor)
		free(data->textures.floor);
	if (data->textures.ceiling)
		free(data->textures.ceiling);
}

/**
 * If using with mlx, you would free this with mlx_destroy_image(data->mlx, data->textures.north);
 */
void free_textures(t_data *data)
{
	if (data->textures.north)
		mlx_destroy_image(data->mlx, data->textures.north);
	if (data->textures.south)
		mlx_destroy_image(data->mlx, data->textures.south);
	if (data->textures.east)
		mlx_destroy_image(data->mlx, data->textures.east);
	if (data->textures.west)
		mlx_destroy_image(data->mlx, data->textures.west);
	if (data->textures.floor)
		mlx_destroy_image(data->mlx, data->textures.floor);
	if (data->textures.ceiling)
		mlx_destroy_image(data->mlx, data->textures.ceiling);
}

void DEBUG_print_data_structs(t_data *data)
{
	printf("Tile [3][0] is: [%c]\n", data->map.grid[3][0]);
	printf("Tile [3][1] is: [%c]\n", data->map.grid[3][1]);
	printf("Tile [3][2] is: [%c]\n", data->map.grid[3][2]);
	printf("Tile [3][3] is: [%c]\n", data->map.grid[3][3]);
	printf("Tile [3][4] is: [%c]\n", data->map.grid[3][4]);
	printf("Tile [3][5] is: [%c]\n", data->map.grid[3][5]);
	printf("Player Location X Saved as: [%f]\n", data->player.x);
	printf("Player Location Y Saved as: [%f]\n", data->player.y);
	printf("Player Direction saved as: [%c]\n", data->player.direction);
}

void DEBUG_free_map_grid(t_data *data)
{
	int index = 0;
	while (data->map.grid[index])
	{
		free(data->map.grid[index]);
		index++;
	}
	free(data->map.grid);
}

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