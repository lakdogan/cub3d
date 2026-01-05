
#include "cub3d.h"
#include "graphical.h"
#include <stdio.h>

// load_sky_tex
int	load_sky_tex(t_data *data)
{
	if (!data->mlx.sky_xpm_path)
	{
		data->mlx.sky_xpm = NULL;
		return (INIT_SUCCED);
	}
	data->mlx.sky_xpm = mlx_load_xpm42(data->mlx.sky_xpm_path);
	if (!data->mlx.sky_xpm)
		printf("Sky: %s\n", mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}
