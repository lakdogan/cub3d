
#include "cub3d.h"
#include "graphical.h"

// zombie_blocked
int	zombie_blocked(t_data *data, t_zombie *z, double x, double y)
{
	double	r;

	r = z->radius;
	if (is_wall(data, x - r, y - r))
		return (1);
	if (is_wall(data, x + r, y - r))
		return (1);
	if (is_wall(data, x - r, y + r))
		return (1);
	if (is_wall(data, x + r, y + r))
		return (1);
	return (0);
}
