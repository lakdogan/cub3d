#include "cub3d.h"
#include "graphical.h"

void	ft_rotate_player(t_data *data)
{
	double	old_dir_x;
	double	old_plane_x;
	double	rot;

	old_dir_x = data->mlx.player.dir_x;
	old_plane_x = data->mlx.player.plane_x;
	rot = data->mlx.player.rotation_speed;
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_LEFT))
		rotate_left(data, old_dir_x, old_plane_x, rot);
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_RIGHT))
		rotate_right(data, old_dir_x, old_plane_x, rot);
}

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

void	ft_mlx(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_ESCAPE))
		mlx_close_window(data->mlx.mlx);
}

void	ft_hook(void *param)
{
	t_data	*data;

	data = param;
	ft_rotate_player(data);
	ft_move_player(data);
	ft_mlx(data);
}
