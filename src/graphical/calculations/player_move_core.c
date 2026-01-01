#include "cub3d.h"
#include "graphical.h"

// checks collisions around the player radius
static int	is_blocked(t_data *data, double x, double y)
{
	if (is_wall(data, x - data->mlx.player.radius, y - data->mlx.player.radius))
		return (1);
	if (is_wall(data, x + data->mlx.player.radius, y - data->mlx.player.radius))
		return (1);
	if (is_wall(data, x - data->mlx.player.radius, y + data->mlx.player.radius))
		return (1);
	if (is_wall(data, x + data->mlx.player.radius, y + data->mlx.player.radius))
		return (1);
	return (0);
}

// attempts to move on each axis if not blocked
void	try_move(t_data *data, double next_x, double next_y)
{
	double	cur_x;
	double	cur_y;

	cur_x = data->mlx.player.center_x;
	cur_y = data->mlx.player.center_y;
	if (!is_blocked(data, next_x, cur_y))
		data->mlx.player.center_x = next_x;
	if (!is_blocked(data, cur_x, next_y))
		data->mlx.player.center_y = next_y;
}
