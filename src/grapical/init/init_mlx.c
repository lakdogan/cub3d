#include "cub3d.h"
#include "graphical.h"
#include <stdio.h>

// init mlx window
int32_t	init_mlx_window(t_data *data)
{
	data->mlx.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", true);
	if (!data->mlx.mlx)
	{
		printf("%s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}

// init mlx img
int32_t	init_mlx_minimap_image(t_data *data)
{
	data->mlx.minimap.img = mlx_new_image(data->mlx.mlx, data->map.width
			* BLOCK_SIZE, data->map.height * BLOCK_SIZE);
	if (!data->mlx.minimap.img)
	{
		mlx_close_window(data->mlx.mlx);
		printf("Minimap: %s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}

int	init_mlx_world_image(t_data *data)
{
	data->mlx.world.img = mlx_new_image(data->mlx.mlx, WIDTH, HEIGHT);
	if (!data->mlx.world.img)
	{
		mlx_close_window(data->mlx.mlx);
		printf("World: %s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}
