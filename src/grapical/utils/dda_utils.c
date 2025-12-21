#include "cub3d.h"
#include "graphical.h"

static int	is_wall_at(t_data *data, int map_x, int map_y)
{
	return (data->map.grid[map_y][map_x] == '1');
}

static int	in_bounds(t_data *data, int map_x, int map_y)
{
	if (map_x < 0 || map_y < 0)
		return (0);
	if (map_y >= data->map.height)
		return (0);
	if (map_x >= data->map.width)
		return (0);
	return (1);
}
