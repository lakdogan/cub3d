#include "cub3d.h"
#include "graphical.h"

// returns fallback floor color
static uint32_t	get_floor_color(void)
{
	return (ft_pixel(80, 70, 60, 255));
}

// draws a solid floor when texture is missing
void	draw_floor_fallback(t_data *data, uint32_t *buf, int split)
{
	int			x;
	int			y;
	int			width;
	int			*wall_ends;
	uint32_t	color;

	wall_ends = data->mlx.wall_ends;
	if (!wall_ends)
		return ;
	width = (int)data->mlx.world.img->width;
	color = get_floor_color();
	y = split;
	while (y < (int)data->mlx.world.img->height)
	{
		x = 0;
		while (x < width)
		{
			if (y > wall_ends[x])
				buf[y * width + x] = color;
			x++;
		}
		y++;
	}
}
