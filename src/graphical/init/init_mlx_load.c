#include "cub3d.h"
#include "graphical.h"
#include <stdio.h>

// creates the world image buffer
int	load_floor_tex(t_data *data)
{
	data->mlx.floor_xpm = mlx_load_xpm42("textures/door_1.xpm42");
	if (!data->mlx.floor_xpm)
		printf("Floor: %s\n", mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

int	load_sky_tex(t_data *data)
{
	data->mlx.sky_xpm = mlx_load_xpm42("textures/door_0.xpm42");
	if (!data->mlx.sky_xpm)
		printf("Sky: %s\n", mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

static int	load_weapon_frame(t_data *data, int idx, const char *path)
{
	data->mlx.weapon_tex[idx] = mlx_load_png(path);
	if (!data->mlx.weapon_tex[idx])
		printf("Weapon %d: %s\n", idx, mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

int	load_weapon_tex(t_data *data)
{
	int	i;

	i = 0;
	while (i < WEAPON_FRAMES)
	{
		data->mlx.weapon_tex[i] = NULL;
		i++;
	}
	if (load_weapon_frame(data, 0, "textures/weaponidle1.png")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_weapon_frame(data, 1, "textures/weaponidle2.png")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_weapon_frame(data, 2, "textures/weaponidle3.png")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_weapon_frame(data, 3, "textures/weaponidle4.png")
		== INIT_FAILED)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}

static int	load_door_frame(t_data *data, int idx, const char *path)
{
	data->mlx.door_xpm[idx] = mlx_load_xpm42(path);
	if (!data->mlx.door_xpm[idx])
		printf("Door %d: %s\n", idx, mlx_strerror(mlx_errno));
	return (INIT_SUCCED);
}

int	load_door_textures(t_data *data)
{
	int	i;

	i = 0;
	while (i < DOOR_FRAMES)
	{
		data->mlx.door_xpm[i] = NULL;
		i++;
	}
	if (load_door_frame(data, 0, "textures/door_0.xpm42")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_door_frame(data, 1, "textures/door_1.xpm42")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_door_frame(data, 2, "textures/door_2.xpm42")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_door_frame(data, 3, "textures/door_3.xpm42")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_door_frame(data, 4, "textures/door_4.xpm42")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_door_frame(data, 5, "textures/door_5.xpm42")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_door_frame(data, 6, "textures/door_6.xpm42")
		== INIT_FAILED)
		return (INIT_FAILED);
	if (load_door_frame(data, 7, "textures/door_7.xpm42")
		== INIT_FAILED)
		return (INIT_FAILED);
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
			"textures/door_4.xpm42", "North") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.south_xpm,
			"textures/door_3.xpm42", "South") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.west_xpm,
			"textures/door_5.xpm42", "West") == INIT_FAILED)
		return (INIT_FAILED);
	if (load_wall_tex(&data->mlx.east_xpm,
			"textures/door_6.xpm42", "East") == INIT_FAILED)
		return (INIT_FAILED);
	return (INIT_SUCCED);
}
