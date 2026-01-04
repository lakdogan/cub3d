
#include "cub3d.h"
#include "graphical.h"

// moves player based on movement keys
void	ft_move_player(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_W))
		move_forwards(data);
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_S))
		move_backwards(data);
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_A))
		move_left_sideways(data);
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_D))
		move_right_sideways(data);
}
