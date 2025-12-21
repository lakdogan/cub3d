#include "cub3d.h"
#include "graphical.h"

static void	try_move(t_data *data, double next_x, double next_y)
{
	double	cur_x;
	double	cur_y;

	cur_x = data->mlx.player.center_x;
	cur_y = data->mlx.player.center_y;
	if (!is_wall(data, next_x, cur_y))
		data->mlx.player.center_x = next_x;
	if (!is_wall(data, cur_x, next_y))
		data->mlx.player.center_y = next_y;
}

void	move_forwards(t_data *data)
{
	double	next_x;
	double	next_y;

	next_x = data->mlx.player.center_x + data->mlx.player.dir_x
		* data->mlx.player.speed;
	next_y = data->mlx.player.center_y + data->mlx.player.dir_y
		* data->mlx.player.speed;
	try_move(data, next_x, next_y);
}

void	move_backwards(t_data *data)
{
	double	next_x;
	double	next_y;

	next_x = data->mlx.player.center_x - data->mlx.player.dir_x
		* data->mlx.player.speed;
	next_y = data->mlx.player.center_y - data->mlx.player.dir_y
		* data->mlx.player.speed;
	try_move(data, next_x, next_y);
}

void	move_left_sideways(t_data *data)
{
	double	next_x;
	double	next_y;

	next_x = data->mlx.player.center_x - data->mlx.player.plane_x
		* data->mlx.player.speed;
	next_y = data->mlx.player.center_y - data->mlx.player.plane_y
		* data->mlx.player.speed;
	try_move(data, next_x, next_y);
}

void	move_right_sideways(t_data *data)
{
	double	next_x;
	double	next_y;

	next_x = data->mlx.player.center_x + data->mlx.player.plane_x
		* data->mlx.player.speed;
	next_y = data->mlx.player.center_y + data->mlx.player.plane_y
		* data->mlx.player.speed;
	try_move(data, next_x, next_y);
}
