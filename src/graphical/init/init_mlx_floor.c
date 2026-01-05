
#include "cub3d.h"
#include "graphical.h"
#include <stdio.h>

// load_floor_tex
int	load_floor_tex(t_data *data)
{
	if (!data->mlx.floor_xpm_path)
	{
		data->mlx.floor_xpm = NULL;
		return (INIT_SUCCED);
	}
	data->mlx.floor_xpm = mlx_load_xpm42(data->mlx.floor_xpm_path);
	if (!data->mlx.floor_xpm)
		printf("Floor: %s\n", mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}
