#include "cub3d.h"
#include "graphical.h"

// returns sky color
static uint32_t	get_sky_color(void)
{
	return (ft_pixel(135, 206, 235, 255));
}

static uint32_t	get_sky_tex_color(t_data *data, int x, int y, int split)
{
	const uint8_t	*tex;
	int				tx;
	int				ty;
	int				idx;

	tex = data->mlx.sky_xpm->texture.pixels;
	tx = (x * (int)data->mlx.sky_xpm->texture.width)
		/ (int)data->mlx.world.img->width;
	ty = (y * (int)data->mlx.sky_xpm->texture.height) / split;
	idx = (ty * (int)data->mlx.sky_xpm->texture.width + tx) * 4;
	return (ft_pixel(tex[idx], tex[idx + 1], tex[idx + 2], tex[idx + 3]));
}

// computes the horizon split with jump offset
int	get_horizon_split(t_data *data)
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

// fills sky color above the horizon
static void	fill_sky(t_data *data, uint32_t *buf, int split)
{
	int			x;
	int			y;
	int			width;
	uint32_t	color;

	width = (int)data->mlx.world.img->width;
	y = 0;
	while (y < split)
	{
		x = 0;
		while (x < width)
		{
			if (data->mlx.sky_xpm)
				color = get_sky_tex_color(data, x, y, split);
			else
				color = get_sky_color();
			buf[y * width + x] = color;
			x++;
		}
		y++;
	}
}

// resets wall end markers for floor drawing
static void	reset_wall_ends(t_data *data)
{
	int	x;
	int	width;

	if (!data->mlx.wall_ends)
		return ;
	width = (int)data->mlx.world.img->width;
	x = 0;
	while (x < width)
	{
		data->mlx.wall_ends[x] = -1;
		x++;
	}
}

// clears the image and redraws the sky
void	clear_world_image(t_data *data)
{
	uint32_t	*buf;
	int			split;

	buf = (uint32_t *)data->mlx.world.img->pixels;
	split = get_horizon_split(data);
	reset_wall_ends(data);
	fill_sky(data, buf, split);
}
