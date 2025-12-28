
#include "cub3d.h"
#include <libft.h>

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
