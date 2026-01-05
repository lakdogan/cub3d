#include "cub3d.h"

int	validate_spawn_count(int spawn_count)
{
	if (spawn_count != 1)
	{
		printf("ERROR: Invalid spawn count: %d spawns found\n", spawn_count);
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

/**
 * Locate Player Start, add validate function and wrapper for direction
 */
int	find_player(t_data *data)
{
	int	x;
	int	y;
	int	spawn_count;

	x = 0;
	spawn_count = 0;
	while (data->map.grid[x])
	{
		y = 0;
		while (data->map.grid[x][y])
		{
			if (data->map.grid[x][y] == 'N' ||
				data->map.grid[x][y] == 'E' ||
				data->map.grid[x][y] == 'S' ||
				data->map.grid[x][y] == 'W')
				spawn_count++;
			y++;
		}
		x++;
	}
	return (spawn_count);
}
