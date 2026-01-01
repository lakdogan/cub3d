#include "cub3d.h"
#include "graphical.h"
#include <stdio.h>

// creates the world image buffer
int	load_floor_tex(t_data *data)
{
	data->mlx.floor_xpm = mlx_load_xpm42("textures/floor.xpm42");
	if (!data->mlx.floor_xpm)
		printf("Floor: %s\n", mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

int	load_sky_tex(t_data *data)
{
	data->mlx.sky_xpm = mlx_load_xpm42("textures/ceiling.xpm42");
	if (!data->mlx.sky_xpm)
		printf("Sky: %s\n", mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

int	load_wall_tex(xpm_t **dst, const char *path, const char *label)
{
	*dst = mlx_load_xpm42(path);
	if (!*dst)
		printf("%s: %s\n", label, mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

int	load_wall_textures(t_data *data)
{
	data->mlx.north_xpm = NULL;
	data->mlx.south_xpm = NULL;
	data->mlx.west_xpm = NULL;
	data->mlx.east_xpm = NULL;
	if (load_wall_tex(&data->mlx.north_xpm,
			"textures/north.xpm42", "North") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.south_xpm,
			"textures/south.xpm42", "South") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.west_xpm,
			"textures/west.xpm42", "West") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.east_xpm,
			"textures/east.xpm42", "East") == INIT_FAILED)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}
