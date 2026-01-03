#include "cub3d.h"
#include "graphical.h"

// handles exit key
static void	handle_exit(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_ESCAPE))
		mlx_close_window(data->mlx.mlx);
}

// toggles mouse lock on key press
static void	handle_mouse_toggle(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_L))
	{
		if (!data->mlx.player.mouse_toggle)
		{
			data->mlx.player.mouse_toggle = 1;
			if (data->mlx.player.mouse_locked)
			{
				data->mlx.player.mouse_locked = 0;
				mlx_set_cursor_mode(data->mlx.mlx, MLX_MOUSE_NORMAL);
			}
			else
			{
				data->mlx.player.mouse_locked = 1;
				mlx_set_cursor_mode(data->mlx.mlx, MLX_MOUSE_DISABLED);
				data->mlx.player.mouse_init = 0;
			}
		}
	}
	else
		data->mlx.player.mouse_toggle = 0;
}

// starts jump on key press
static void	handle_jump(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_SPACE))
	{
		if (!data->mlx.player.jump_pressed)
		{
			data->mlx.player.jump_pressed = 1;
			if (!data->mlx.player.jumping)
			{
				data->mlx.player.jumping = 1;
				data->mlx.player.jump_vel = JUMP_VEL;
			}
		}
	}
	else
		data->mlx.player.jump_pressed = 0;
}

static void	handle_swing(t_data *data)
{
	if (mlx_is_mouse_down(data->mlx.mlx, MLX_MOUSE_BUTTON_LEFT))
	{
		if (!data->mlx.player.swing_pressed)
		{
			data->mlx.player.swing_pressed = 1;
			if (!data->mlx.player.swinging)
			{
				data->mlx.player.swinging = 1;
				data->mlx.player.swing_frame = 0;
			}
		}
	}
	else
		data->mlx.player.swing_pressed = 0;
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

static int	open_door_at(t_data *data, int map_x, int map_y)
{
	int	state;

	if (!is_door_tile(data, map_x, map_y))
		return (0);
	state = door_state(data, map_x, map_y);
	if (state == DOOR_STATE_CLOSED || state == DOOR_STATE_CLOSING)
	{
		set_door_state(data, map_x, map_y, DOOR_STATE_OPENING);
		return (1);
	}
	return (0);
}

static void	try_open_near_door(t_data *data)
{
	int	map_x;
	int	map_y;

	map_x = (int)(data->mlx.player.pos_x + data->mlx.player.dir_x);
	map_y = (int)(data->mlx.player.pos_y + data->mlx.player.dir_y);
	if (open_door_at(data, map_x, map_y))
		return ;
	map_x = (int)data->mlx.player.pos_x;
	map_y = (int)data->mlx.player.pos_y;
	open_door_at(data, map_x, map_y);
}

static void	handle_door(t_data *data)
{
	if (mlx_is_key_down(data->mlx.mlx, MLX_KEY_E))
	{
		if (!data->mlx.player.door_pressed)
		{
			data->mlx.player.door_pressed = 1;
			try_open_near_door(data);
		}
	}
	else
		data->mlx.player.door_pressed = 0;
}

// handles misc mlx key events
void	ft_mlx(t_data *data)
{
	handle_exit(data);
	handle_mouse_toggle(data);
	handle_jump(data);
	handle_swing(data);
	handle_door(data);
}
