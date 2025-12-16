#include "cub3d.h"
#include "graphical.h"

// player starting position and movement speed
void	init_player(t_data *data)
{
	data->mlx.player.start_x = 0.0f;
	data->mlx.player.start_y = 0.0f;
	data->mlx.player.speed = 5.0f;
	data->mlx.player.size = 10.0f;
	data->mlx.player.color = ft_pixel(255, 0, 0, 255);
	data->mlx.player.marker_color = ft_pixel(255, 255, 0, 255);
	data->mlx.player.already_initialized = 0;
	data->mlx.player.marker_printed = 0;
}
