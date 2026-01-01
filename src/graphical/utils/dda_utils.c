#include "cub3d.h"
#include "graphical.h"

// checks a map cell for a wall with bounds safety
int	is_wall_at(t_data *data, int map_x, int map_y)
{
	if (!data->map.grid)
		return (1);
	if (map_x < 0 || map_y < 0)
		return (1);
	if (map_y >= data->map.height || map_x >= data->map.width)
		return (1);
	if (!data->map.grid[map_y] || !data->map.grid[map_y][map_x])
		return (1);
	return (data->map.grid[map_y][map_x] == '1');
}

// verifies map coordinates are inside the grid
int	in_bounds(t_data *data, int map_x, int map_y)
{
	if (map_x < 0 || map_y < 0)
		return (0);
	if (map_y >= data->map.height)
		return (0);
	if (map_x >= data->map.width)
		return (0);
	return (1);
}
