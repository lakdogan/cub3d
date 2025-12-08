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
	// if (data->textures.floor)
	// 	mlx_destroy_image(data->mlx, data->textures.floor);
	// if (data->textures.ceiling)
	// 	mlx_destroy_image(data->mlx, data->textures.ceiling);
}