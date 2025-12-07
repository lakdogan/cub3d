#include "cub3d.h"
#include "graphical.h"

int32_t	mlx_start(t_data *data)
{
	int	posX;
	int	posY;

	// init mlx window
	if (!(data->mlx.mlx = mlx_init(WIDTH, HEIGHT, "cub3D", true)))
	{
		puts(mlx_strerror(mlx_errno));
		return (EXIT_FAILURE);
	}
	// init mlx img
	if (!(data->mlx.frame.img = mlx_new_image(data->mlx.mlx, WIDTH, HEIGHT)))
	{
		mlx_close_window(data->mlx.mlx);
		puts(mlx_strerror(mlx_errno));
		return (EXIT_FAILURE);
	}
	// center image on the window
	posX = (WIDTH - data->mlx.frame.img->width) / 2;
	posY = (HEIGHT - data->mlx.frame.img->height) / 2;
	if (mlx_image_to_window(data->mlx.mlx, data->mlx.frame.img, posX, posY) ==
		-1)
	{
		mlx_close_window(data->mlx.mlx);
		puts(mlx_strerror(mlx_errno));
		return (EXIT_FAILURE);
	}
	init_player(data);

	
	mlx_loop_hook(data->mlx.mlx, game_loop, data);
	mlx_loop_hook(data->mlx.mlx, ft_hook, data);
	mlx_loop(data->mlx.mlx);
	mlx_terminate(data->mlx.mlx);
	return (EXIT_SUCCESS);
}
