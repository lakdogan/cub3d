#include "cub3d.h"
#include "graphical.h"

void	move_forwards(t_data *data)
{
	data->mlx.player.center_x += data->mlx.player.dir_x
		* data->mlx.player.speed;
	data->mlx.player.center_y += data->mlx.player.dir_y
		* data->mlx.player.speed;
}

void	move_backwards(t_data *data)
{
	data->mlx.player.center_x -= data->mlx.player.dir_x
		* data->mlx.player.speed;
	data->mlx.player.center_y -= data->mlx.player.dir_y
		* data->mlx.player.speed;
}

void	move_left_sideways(t_data *data)
{
	data->mlx.player.center_x -= data->mlx.player.plane_x
		* data->mlx.player.speed;
	data->mlx.player.center_y -= data->mlx.player.plane_y
		* data->mlx.player.speed;
}

void	move_right_sideways(t_data *data)
{
	data->mlx.player.center_x += data->mlx.player.plane_x
		* data->mlx.player.speed;
	data->mlx.player.center_y += data->mlx.player.plane_y
		* data->mlx.player.speed;
}
