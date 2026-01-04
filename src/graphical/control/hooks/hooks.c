
#include "cub3d.h"
#include "graphical.h"

// per-frame hook for input and updates
void	ft_hook(void *param)
{
	t_data	*data;

	data = param;
	ft_rotate_player(data);
	ft_move_player(data);
	ft_mlx(data);
}
