#include "cub3d.h"

/**
 * prints validation errors
 */
void	validation_errors(t_data *data)
{
	if (data->error == INVALID_ARGUMENT_COUNT)
		ft_printf("ERROR: to less or many arguments\n%s", USAGE);
	if (data->error == INVALID_PATH)
		ft_printf("ERROR: This path is invalid\n%s", USAGE);
	if (data->error == INVALID_MAP)
		ft_printf("ERROR: Map is invalid/broken\n%s", USAGE);
}

/**
 * top level error msg dispatcher
 * calls function and maybe functions in future
 * to print error msg depending on
 * the integer value of
 * data.error
 */
void	send_error_msg(t_data *data)
{
	validation_errors(data);
}

void free_textures(t_data *data)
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