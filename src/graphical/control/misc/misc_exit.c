
#include "cub3d.h"
#include "graphical.h"

// handle_exit
void	handle_exit(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_ESCAPE))
		mlx_close_window(data->mlx.mlx);
}
