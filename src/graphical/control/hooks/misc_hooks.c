
#include "cub3d.h"
#include "graphical.h"

// ft_mlx
void	ft_mlx(t_data *data)
{
	handle_exit(data);
	handle_mouse_toggle(data);
	handle_jump(data);
	handle_swing(data);
	handle_door(data);
}
