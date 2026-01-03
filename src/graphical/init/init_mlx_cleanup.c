#include "cub3d.h"
#include "graphical.h"
#include <stdlib.h>
#include <stdio.h>

static void	free_door_buffers(t_data *data)
{
	free(data->mlx.door_hits);
	free(data->mlx.door_side);
	free(data->mlx.door_map_x);
	free(data->mlx.door_map_y);
	free(data->mlx.door_dist);
	data->mlx.door_hits = NULL;
	data->mlx.door_side = NULL;
	data->mlx.door_map_x = NULL;
	data->mlx.door_map_y = NULL;
	data->mlx.door_dist = NULL;
}

static int	alloc_door_buffers(t_data *data)
{
	data->mlx.door_hits = malloc(sizeof(int) * WIDTH);
	if (!data->mlx.door_hits)
		return (INIT_FAILED);
	data->mlx.door_side = malloc(sizeof(int) * WIDTH * DOOR_OVERLAYS);
	if (!data->mlx.door_side)
		return (INIT_FAILED);
	data->mlx.door_map_x = malloc(sizeof(int) * WIDTH * DOOR_OVERLAYS);
	if (!data->mlx.door_map_x)
		return (INIT_FAILED);
	data->mlx.door_map_y = malloc(sizeof(int) * WIDTH * DOOR_OVERLAYS);
	if (!data->mlx.door_map_y)
		return (INIT_FAILED);
	data->mlx.door_dist = malloc(sizeof(double) * WIDTH * DOOR_OVERLAYS);
	if (!data->mlx.door_dist)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}

static int	alloc_failed(t_data *data)
{
	free_door_buffers(data);
	free(data->mlx.wall_ends);
	data->mlx.wall_ends = NULL;
	cleanup_wall_tex(data);
	cleanup_world_tex(data);
	mlx_delete_image(data->mlx.mlx, data->mlx.world.img);
	mlx_close_window(data->mlx.mlx);
	printf("World: %s\n", mlx_strerror(mlx_errno));
	return (INIT_FAILED);
}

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
	int	i;

	if (data->mlx.floor_xpm)
		mlx_delete_xpm42(data->mlx.floor_xpm);
	if (data->mlx.sky_xpm)
		mlx_delete_xpm42(data->mlx.sky_xpm);
	i = 0;
	while (i < WEAPON_FRAMES)
	{
		if (data->mlx.weapon_tex[i])
			mlx_delete_texture(data->mlx.weapon_tex[i]);
		i++;
	}
	i = 0;
	while (i < DOOR_FRAMES)
	{
		if (data->mlx.door_xpm[i])
			mlx_delete_xpm42(data->mlx.door_xpm[i]);
		i++;
	}
}

// allocates wall end buffer for floor drawing
int	alloc_wall_ends(t_data *data)
{
	data->mlx.wall_ends = NULL;
	data->mlx.door_hits = NULL;
	data->mlx.door_side = NULL;
	data->mlx.door_map_x = NULL;
	data->mlx.door_map_y = NULL;
	data->mlx.door_dist = NULL;
	data->mlx.wall_ends = malloc(sizeof(int) * WIDTH);
	if (!data->mlx.wall_ends)
		return (alloc_failed(data));
	if (alloc_door_buffers(data) == INIT_FAILED)
		return (alloc_failed(data));
	return (INIT_SUCCED);
}
