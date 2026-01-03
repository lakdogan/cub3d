#include "cub3d.h"
#include "graphical.h"

static int	get_swing_offset(t_data *data, int max)
{
	int	frame;
	int	mid;
	int	offset;

	if (!data->mlx.player.swinging)
		return (0);
	frame = data->mlx.player.swing_frame;
	mid = WEAPON_SWING_FRAMES / 2;
	if (mid <= 0)
		return (0);
	if (frame <= mid)
		offset = (max * frame) / mid;
	else
		offset = (max * (WEAPON_SWING_FRAMES - frame)) / mid;
	return (offset);
}

static int	get_weapon_frame(t_data *data)
{
	int	frame;
	int	mid;
	int	idx;

	if (!data->mlx.player.swinging)
		return (data->mlx.player.idle_frame);
	frame = data->mlx.player.swing_frame;
	mid = WEAPON_SWING_FRAMES / 2;
	if (mid <= 0)
		return (0);
	if (frame > mid)
		frame = WEAPON_SWING_FRAMES - frame;
	idx = (frame * (WEAPON_FRAMES - 1)) / mid;
	if (idx >= WEAPON_FRAMES)
		idx = WEAPON_FRAMES - 1;
	if (idx < 0)
		idx = 0;
	return (idx);
}

static int	get_scaled_size(int size)
{
	int	scaled;

	scaled = size * WEAPON_SCALE / 100;
	if (scaled <= 0)
		scaled = 1;
	return (scaled);
}

static int	get_weapon_offset_x(t_data *data, int draw_w)
{
	int	world_w;
	int	x;

	world_w = (int)data->mlx.world.img->width;
	x = (world_w - draw_w) / 2 + WEAPON_OFFSET_X;
	x += get_swing_offset(data, WEAPON_SWING_MAX_X);
	return (x);
}

static int	get_weapon_offset_y(t_data *data, int draw_h)
{
	int	world_h;
	int	y;

	world_h = (int)data->mlx.world.img->height;
	y = world_h - draw_h + WEAPON_OFFSET_Y;
	y += get_swing_offset(data, WEAPON_SWING_MAX_Y);
	return (y);
}

static void	init_weapon_draw(t_weapon_draw *wd, t_data *data,
		mlx_texture_t *tex)
{
	wd->data = data;
	wd->tex = tex;
	wd->draw_w = get_scaled_size((int)tex->width);
	wd->draw_h = get_scaled_size((int)tex->height);
	wd->off_x = get_weapon_offset_x(data, wd->draw_w);
	wd->off_y = get_weapon_offset_y(data, wd->draw_h);
}

static void	draw_weapon_row(t_weapon_draw *wd, int row)
{
	int				x;
	int				src_x;
	int				src_y;
	int				idx;
	const uint8_t	*pix;

	pix = wd->tex->pixels;
	src_y = (row * (int)wd->tex->height) / wd->draw_h;
	x = 0;
	while (x < wd->draw_w)
	{
		src_x = (x * (int)wd->tex->width) / wd->draw_w;
		idx = (src_y * (int)wd->tex->width + src_x) * 4;
		if (pix[idx + 3] != 0)
			put_pixel(wd->data->mlx.world.img, wd->off_x + x,
				wd->off_y + row, ft_pixel(pix[idx], pix[idx + 1],
					pix[idx + 2], pix[idx + 3]));
		x++;
	}
}

static void	draw_weapon_pixels(t_weapon_draw *wd)
{
	int	y;

	y = 0;
	while (y < wd->draw_h)
	{
		draw_weapon_row(wd, y);
		y++;
	}
}

void	draw_weapon(t_data *data)
{
	int				idx;
	mlx_texture_t	*tex;
	t_weapon_draw	wd;

	idx = get_weapon_frame(data);
	if (idx < 0 || idx >= WEAPON_FRAMES)
		return ;
	tex = data->mlx.weapon_tex[idx];
	if (!tex)
		return ;
	init_weapon_draw(&wd, data, tex);
	draw_weapon_pixels(&wd);
}
