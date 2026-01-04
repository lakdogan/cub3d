
#include "cub3d.h"
#include "graphical.h"

// ray_finish
double	ray_finish(t_raycol *rc, t_ray *r)
{
	rc->side = r->side;
	rc->map_x = r->map_x;
	rc->map_y = r->map_y;
	return (ray_dist(r));
}
