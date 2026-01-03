#include "cub3d.h"
#include "graphical.h"
#include <stdlib.h>

static int	door_index(t_data *data, int map_x, int map_y)
{
	return (map_y * data->map.width + map_x);
}

static void	clear_doors(t_data *data, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		data->map.door_state[i] = DOOR_STATE_CLOSED;
		data->map.door_offset[i] = 0.0;
		i++;
	}
}

int	init_doors(t_data *data)
{
	int	size;

	size = data->map.width * data->map.height;
	if (size <= 0)
		return (INIT_FAILED);
	data->map.door_state = malloc(sizeof(char) * size);
	if (!data->map.door_state)
		return (INIT_FAILED);
	data->map.door_offset = malloc(sizeof(double) * size);
	if (!data->map.door_offset)
	{
		free(data->map.door_state);
		data->map.door_state = NULL;
		return (INIT_FAILED);
	}
	clear_doors(data, size);
	return (INIT_SUCCED);
}

void	free_doors(t_data *data)
{
	free(data->map.door_state);
	free(data->map.door_offset);
	data->map.door_state = NULL;
	data->map.door_offset = NULL;
}

int	door_state(t_data *data, int map_x, int map_y)
{
	int	idx;

	if (!data->map.door_state)
		return (DOOR_STATE_CLOSED);
	if (!in_bounds(data, map_x, map_y))
		return (DOOR_STATE_CLOSED);
	idx = door_index(data, map_x, map_y);
	return (data->map.door_state[idx]);
}

void	set_door_state(t_data *data, int map_x, int map_y, int state)
{
	int	idx;

	if (!data->map.door_state)
		return ;
	if (!in_bounds(data, map_x, map_y))
		return ;
	idx = door_index(data, map_x, map_y);
	data->map.door_state[idx] = (char)state;
}

double	door_offset(t_data *data, int map_x, int map_y)
{
	int	idx;

	if (!data->map.door_offset)
		return (0.0);
	if (!in_bounds(data, map_x, map_y))
		return (0.0);
	idx = door_index(data, map_x, map_y);
	return (data->map.door_offset[idx]);
}

void	set_door_offset(t_data *data, int map_x, int map_y, double offset)
{
	int	idx;

	if (!data->map.door_offset)
		return ;
	if (!in_bounds(data, map_x, map_y))
		return ;
	if (offset < 0.0)
		offset = 0.0;
	if (offset > 1.0)
		offset = 1.0;
	idx = door_index(data, map_x, map_y);
	data->map.door_offset[idx] = offset;
}

static int	is_door_tile(t_data *data, int map_x, int map_y)
{
	if (!in_bounds(data, map_x, map_y))
		return (0);
	if (!data->map.grid || !data->map.grid[map_y])
		return (0);
	if (!data->map.grid[map_y][map_x])
		return (0);
	return (data->map.grid[map_y][map_x] == DOOR_CLOSED);
}

static int	player_far_from_door(t_data *data, int map_x, int map_y)
{
	int	dx;
	int	dy;

	dx = (int)data->mlx.player.pos_x - map_x;
	dy = (int)data->mlx.player.pos_y - map_y;
	if (dx * dx + dy * dy >= 4)
		return (1);
	return (0);
}

static void	update_door_cell(t_data *data, int map_x, int map_y)
{
	int		state;
	double	offset;

	state = door_state(data, map_x, map_y);
	if (state == DOOR_STATE_OPEN
		&& player_far_from_door(data, map_x, map_y))
		state = DOOR_STATE_CLOSING;
	if (state != DOOR_STATE_OPENING && state != DOOR_STATE_CLOSING)
		return ;
	offset = door_offset(data, map_x, map_y);
	if (state == DOOR_STATE_OPENING)
		offset += DOOR_SPEED;
	else
		offset -= DOOR_SPEED;
	if (offset >= 1.0)
		state = DOOR_STATE_OPEN;
	if (offset <= 0.0)
		state = DOOR_STATE_CLOSED;
	set_door_offset(data, map_x, map_y, offset);
	set_door_state(data, map_x, map_y, state);
}

void	update_doors(t_data *data)
{
	int	y;
	int	x;

	if (!data->map.grid || !data->map.door_state)
		return ;
	y = 0;
	while (y < data->map.height)
	{
		x = 0;
		while (x < data->map.width)
		{
			if (is_door_tile(data, x, y))
				update_door_cell(data, x, y);
			x++;
		}
		y++;
	}
}
