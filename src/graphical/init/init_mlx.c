#include "cub3d.h"
#include "graphical.h"
#include <stdlib.h>
#include <stdio.h>

// init mlx window
// initializes mlx window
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
// creates the minimap image buffer
int32_t	init_mlx_minimap_image(t_data *data)
{
	data->mlx.minimap.img = mlx_new_image(data->mlx.mlx, MINIMAP_VIEW_WIDTH,
			MINIMAP_VIEW_HEIGHT);
	if (!data->mlx.minimap.img)
	{
		mlx_close_window(data->mlx.mlx);
		printf("Minimap: %s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}

// creates the world image buffer
static int	load_floor_tex(t_data *data)
{
	data->mlx.floor_xpm = mlx_load_xpm42("textures/floor.xpm42");
	if (!data->mlx.floor_xpm)
	{
		mlx_delete_image(data->mlx.mlx, data->mlx.world.img);
		mlx_close_window(data->mlx.mlx);
		printf("Floor: %s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}

static int	load_sky_tex(t_data *data)
{
	data->mlx.sky_xpm = mlx_load_xpm42("textures/ceiling.xpm42");
	if (!data->mlx.sky_xpm)
	{
		mlx_delete_xpm42(data->mlx.floor_xpm);
		mlx_delete_image(data->mlx.mlx, data->mlx.world.img);
		mlx_close_window(data->mlx.mlx);
		printf("Sky: %s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}

static void	cleanup_wall_tex(t_data *data)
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

static void	cleanup_world_tex(t_data *data)
{
	if (data->mlx.floor_xpm)
		mlx_delete_xpm42(data->mlx.floor_xpm);
	if (data->mlx.sky_xpm)
		mlx_delete_xpm42(data->mlx.sky_xpm);
}

static int	load_wall_tex(xpm_t **dst, const char *path, const char *label)
{
	*dst = mlx_load_xpm42(path);
	if (!*dst)
	{
		printf("%s: %s\n", label, mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	return (INIT_SUCCED);
}

static int	load_wall_textures(t_data *data)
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

// allocates wall end buffer for floor drawing
static int	alloc_wall_ends(t_data *data)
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

// creates the world image buffer
int	init_mlx_world_image(t_data *data)
{
	data->mlx.world.img = mlx_new_image(data->mlx.mlx, WIDTH, HEIGHT);
	if (!data->mlx.world.img)
	{
		mlx_close_window(data->mlx.mlx);
		printf("World: %s\n", mlx_strerror(mlx_errno));
		return (INIT_FAILED);
	}
	data->mlx.floor_xpm = NULL;
	data->mlx.sky_xpm = NULL;
	if (load_floor_tex(data) == INIT_FAILED)
		return (INIT_FAILED);
	if (load_sky_tex(data) == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_textures(data) == INIT_FAILED)
	{
		cleanup_wall_tex(data);
		cleanup_world_tex(data);
		mlx_delete_image(data->mlx.mlx, data->mlx.world.img);
		mlx_close_window(data->mlx.mlx);
		return (INIT_FAILED);
	}
	if (alloc_wall_ends(data) == INIT_FAILED)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}
