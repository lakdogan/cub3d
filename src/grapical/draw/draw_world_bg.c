#include "cub3d.h"
#include "graphical.h"

// returns sky color
static uint32_t	get_sky_color(void)
{
	return (ft_pixel(135, 206, 235, 255));
}

// returns floor color
static uint32_t	get_floor_color(void)
{
	return (ft_pixel(255, 255, 255, 255));
}

// computes the horizon split with jump offset
static int	get_horizon_split(t_data *data)
{
	int	split;
	int	height;

	height = (int)data->mlx.world.img->height;
	split = (int)(height / 2 + data->mlx.player.jump_offset);
	if (split < 0)
		return (0);
	if (split > height)
		return (height);
	return (split);
}

// clears the image and redraws floor and ceiling
void	clear_world_image(t_data *data)
{
	uint32_t	x;
	uint32_t	y;
	uint32_t	*buf;
	int			split;

	buf = (uint32_t *)data->mlx.world.img->pixels;
	split = get_horizon_split(data);
	y = 0;
	while (y < data->mlx.world.img->height)
	{
		x = 0;
		while (x < data->mlx.world.img->width)
		{
			if ((int)y < split)
				buf[y * data->mlx.world.img->width + x] = get_sky_color();
			else
				buf[y * data->mlx.world.img->width + x] = get_floor_color();
			x++;
		}
		y++;
	}
}
