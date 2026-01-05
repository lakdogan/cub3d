
#include "cub3d.h"
#include "graphical.h"

// zombie_draw_stripes
void	zombie_draw_stripes(t_zombie_draw *dr)
{
	int	stripe;

	stripe = dr->start_x;
	while (stripe < dr->end_x)
	{
		if (stripe >= 0 && stripe < WIDTH
			&& dr->transform_y < dr->data->mlx.zbuffer[stripe])
			zombie_draw_column(dr, stripe);
		stripe++;
	}
}
