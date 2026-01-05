
#include "cub3d.h"
#include "graphical.h"

// door_slice_end
int	door_slice_end(t_data *data, t_raycol *rc, int start, int end)
{
	double	offset;
	int		height;
	int		cut;

	offset = door_offset(data, rc->map_x, rc->map_y);
	if (offset >= 1.0)
		return (start - 1);
	height = end - start + 1;
	cut = (int)((double)height * (1.0 - offset));
	if (cut <= 0)
		return (start - 1);
	return (start + cut - 1);
}
