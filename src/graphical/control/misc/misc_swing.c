
#include "cub3d.h"
#include "graphical.h"

// handle_swing
void	handle_swing(t_data *data)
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
			zombie_try_hit(data);
		}
	}
	else
		data->mlx.player.swing_pressed = 0;
}
