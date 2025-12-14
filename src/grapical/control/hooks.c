#include "cub3d.h"
#include "graphical.h"

void ft_hook(void *param)
{
    t_data *data = param;

    if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_ESCAPE))
        mlx_close_window(data->mlx.mlx);

    // Movement keyhooks: to change the player's coordinates WSAD
    if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_W))
        data->mlx.player.start_y -= data->mlx.player.speed;
    if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_S))
        data->mlx.player.start_y += data->mlx.player.speed;
    if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_A))
        data->mlx.player.start_x -= data->mlx.player.speed;
    if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_D))
        data->mlx.player.start_x += data->mlx.player.speed;
}
