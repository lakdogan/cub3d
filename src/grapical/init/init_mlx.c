#include "cub3d.h"
#include "graphical.h"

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
int32_t	init_mlx_image(t_data *data)
{
	data->mlx.frame.img = mlx_new_image(data->mlx.mlx, WIDTH, HEIGHT);
	if (!data->mlx.frame.img)
	{
		mlx_close_window(data->mlx.mlx);
		printf("%s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}
