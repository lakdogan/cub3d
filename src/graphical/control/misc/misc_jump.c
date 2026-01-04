
#include "cub3d.h"
#include "graphical.h"

// handle_jump
void	handle_jump(t_data *data)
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
