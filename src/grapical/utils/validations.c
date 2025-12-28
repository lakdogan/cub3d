#include "cub3d.h"
#include "graphical.h"

// checks if a world position hits a wall tile
int	is_wall(t_data *data, double px, double py)
{
	int	map_x;
	int	map_y;

	map_x = (int)(px / (double)BLOCK_SIZE);
	map_y = (int)(py / (double)BLOCK_SIZE);
	if (map_x < 0 || map_y < 0)
		return (1);
	if (!data->map.grid[map_y] || !data->map.grid[map_y][map_x])
		return (1);
	return (data->map.grid[map_y][map_x] == '1');
}
