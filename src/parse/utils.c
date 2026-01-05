#include "cub3d.h"
#include <libft.h>

/**
 * 
 */
void	free_textures(t_data *data)
{
	if (data->mlx.north_xpm_path)
		free(data->mlx.north_xpm_path);
	if (data->mlx.south_xpm_path)
		free(data->mlx.south_xpm_path);
	if (data->mlx.east_xpm_path)
		free(data->mlx.east_xpm_path);
	if (data->mlx.west_xpm_path)
		free(data->mlx.west_xpm_path);
	if (data->mlx.floor_xpm_path)
		free(data->mlx.floor_xpm_path);
	if (data->mlx.sky_xpm_path)
		free(data->mlx.sky_xpm_path);
}

void	free_map_grid(t_data *data)
{
	int	index;

	index = 0;
	while (data->map.grid[index])
	{
		free(data->map.grid[index]);
		index++;
	}
	free(data->map.grid);
}

/**
 * print the map after it was parsed.
 */
void	print_map(t_data *data)
{
	int	index;

	index = 0;
	printf("Grid Height from t_data: %d\n", data->map.height);
	printf("Grid Width from t_data: %d\n", data->map.width);
	while (data->map.grid[index])
	{
		printf("[%d] %s\n", index, data->map.grid[index]);
		index++;
	}
}
