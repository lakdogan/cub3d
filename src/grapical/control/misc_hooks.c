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

// handles misc mlx key events
void	ft_mlx(t_data *data)
{
	handle_exit(data);
	handle_mouse_toggle(data);
	handle_jump(data);
}
