
#include "cub3d.h"
#include "graphical.h"

// ray_dist
double	ray_dist(t_ray *r)
{
	if (r->side == 0)
		return (r->side_x - r->delta_x);
	return (r->side_y - r->delta_y);
}
