#include "cub3d.h"
#include "graphical.h"
#include <stdlib.h>
#include <stdio.h>

void	cleanup_wall_tex(t_data *data)
{
	if (data->mlx.north_xpm)
		mlx_delete_xpm42(data->mlx.north_xpm);
	if (data->mlx.south_xpm)
		mlx_delete_xpm42(data->mlx.south_xpm);
	if (data->mlx.west_xpm)
		mlx_delete_xpm42(data->mlx.west_xpm);
	if (data->mlx.east_xpm)
		mlx_delete_xpm42(data->mlx.east_xpm);
}

void	cleanup_world_tex(t_data *data)
{
	if (data->mlx.floor_xpm)
		mlx_delete_xpm42(data->mlx.floor_xpm);
	if (data->mlx.sky_xpm)
		mlx_delete_xpm42(data->mlx.sky_xpm);
}

// allocates wall end buffer for floor drawing
int	alloc_wall_ends(t_data *data)
{
	data->mlx.wall_ends = malloc(sizeof(int) * WIDTH);
	if (!data->mlx.wall_ends)
	{
		cleanup_wall_tex(data);
		cleanup_world_tex(data);
		mlx_delete_image(data->mlx.mlx, data->mlx.world.img);
		mlx_close_window(data->mlx.mlx);
		printf("World: %s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}
