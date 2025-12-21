#include "cub3d.h"
#include "graphical.h"

void	ray_init(t_data *data, t_ray *r, double ray_dir_x, double ray_dir_y)
{
	r->pos_x = data->mlx.player.pos_x;
	r->pos_y = data->mlx.player.pos_y;
	r->ray_dir_x = ray_dir_x;
	r->ray_dir_y = ray_dir_y;
	r->map_x = (int)r->pos_x;
	r->map_y = (int)r->pos_y;
	r->hit = 0;
	r->side = 0;
	ray_set_deltas(r);
	ray_set_steps_and_sides(r);
}
