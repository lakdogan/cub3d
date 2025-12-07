#include "graphical.h"
#include "cub3d.h"

void    init_player(t_data *data)
{
    // player starting position
    data->mlx.player.x = 100.0f;
    data->mlx.player.y = 200.0f;
    // movement speed
    data->mlx.player.speed = 5.0f;
}
