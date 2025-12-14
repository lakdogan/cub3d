#include "cub3d.h"
#include "graphical.h"

int32_t	mlx_start(t_data *data)
{
	if (!init_mlx_window(data) || !init_mlx_image(data))
		return (ERROR);
	if (!place_image_on_window(data))
		return (ERROR);
	init_player(data);
	mlx_loop_hook(data->mlx.mlx, game_loop, data);
	mlx_loop(data->mlx.mlx);
	mlx_terminate(data->mlx.mlx);
	return (EXIT_SUCCESS);
}
