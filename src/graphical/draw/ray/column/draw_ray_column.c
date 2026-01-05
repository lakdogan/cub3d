
#include "cub3d.h"
#include "graphical.h"

// draw_column_at
void	draw_column_at(t_data *data, mlx_image_t *img, int x)
{
	t_raycol	rc;

	init_raycol(data, img, &rc, x);
	rc.dist = cast_ray_dda(data, &rc);
	rc.jump_offset = ray_jump_offset(data, rc.dist);
	ray_draw_column(&rc);
	ray_store_depth_buffer(data, &rc, x);
	ray_store_door_hits(data, &rc, x);
}
