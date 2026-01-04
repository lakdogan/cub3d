
#include "cub3d.h"
#include "graphical.h"

// main game loop function
void	game_loop(void *param)
{
	t_data	*data;

	data = param;
	get_fps_info();
	render_frame(data);
	ft_hook(data);
}
