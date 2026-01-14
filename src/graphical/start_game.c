
#include "cub3d.h"
#include "graphical.h"

// hardcode texture paths and colors;
void	init_tex_paths(t_data *data)
{
	// data->mlx.sky_xpm_path = "textures/door_0.xpm42"; // if initialized with NULL
	// data->mlx.floor_xpm_path = "textures/door_1.xpm42"; // then the following colours will apply instead
	// data->mlx.sky_xpm_path = NULL; 
	// data->mlx.floor_xpm_path = NULL;
	data->mlx.floor_colour = ft_pixel(220, 100, 0, 255); // color passing as three integers a=220, b=100, c=0, the third one is always 255
	data->mlx.ceiling_colour = ft_pixel(225, 30, 0, 255);
	// data->mlx.north_xpm_path = "textures/door_4.xpm42";
	// data->mlx.south_xpm_path = "textures/door_3.xpm42";
	// data->mlx.east_xpm_path = "textures/door_6.xpm42";
	// data->mlx.west_xpm_path = "textures/door_5.xpm42";
}

// sets up mlx and enters the main loop
int32_t	mlx_start(t_data *data)
{
	// init_tex_paths(data); // this tex_paths should get initialized from the parser and that function should be deleted after
	if (init_doors(data) == INIT_FAILED)
		return (ERROR);
	if (!init_mlx_window(data) || !init_mlx_minimap_image(data)
		|| !init_mlx_world_image(data))
	{
		free_doors(data);
		return (ERROR);
	}
	if (!place_world_on_window(data) || !place_minimap_on_window(data))
	{
		free_doors(data);
		return (ERROR);
	}
	init_player(data);
	init_zombie(data);
	init_mouse_hooks(data);
	mlx_loop_hook(data->mlx.mlx, game_loop, data);
	mlx_loop(data->mlx.mlx);
	mlx_terminate(data->mlx.mlx);
	free_zombie(data);
	free_doors(data);
	return (EXIT_SUCCESS);
}
