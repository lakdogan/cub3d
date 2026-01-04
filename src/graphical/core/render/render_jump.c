
#include "cub3d.h"
#include "graphical.h"

// update_jump
void	update_jump(t_data *data)
{
	if (!data->mlx.player.jumping)
		return ;
	data->mlx.player.jump_vel -= JUMP_GRAVITY;
	data->mlx.player.jump_offset += data->mlx.player.jump_vel;
	if (data->mlx.player.jump_offset > JUMP_MAX)
	{
		data->mlx.player.jump_offset = JUMP_MAX;
		data->mlx.player.jump_vel = 0.0;
	}
	if (data->mlx.player.jump_offset <= 0.0)
	{
		data->mlx.player.jump_offset = 0.0;
		data->mlx.player.jump_vel = 0.0;
		data->mlx.player.jumping = 0;
	}
}
