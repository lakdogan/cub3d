#include "cub3d.h"
#include "graphical.h"

// rgb && a (opacity/transparency)
// packs rgba components into one pixel
uint32_t	ft_pixel(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	return (a << 24 | b << 16 | g << 8 | r);
}

// redraws the image into black
// clears the minimap image buffer
void	clear_image(t_data *data)
{
	uint32_t	i;
	uint32_t	*buf;
	uint32_t	color;

	color = ft_pixel(255, 0, 0, 0);
	buf = (uint32_t *)data->mlx.minimap.img->pixels;
	i = 0;
	while (i < data->mlx.minimap.img->width * data->mlx.minimap.img->height)
		buf[i++] = color;
}

// updates jump animation state
static void	update_jump(t_data *data)
{
	if (!data->mlx.player.jumping)
		return ;
	data->mlx.player.jump_vel -= JUMP_GRAVITY;
	data->mlx.player.jump_offset += data->mlx.player.jump_vel;
	if (data->mlx.player.jump_offset > JUMP_MAX)
	{
		data->mlx.player.jump_offset = JUMP_MAX;
		data->mlx.player.jump_vel = 0.0;
	}
	if (data->mlx.player.jump_offset <= 0.0)
	{
		data->mlx.player.jump_offset = 0.0;
		data->mlx.player.jump_vel = 0.0;
		data->mlx.player.jumping = 0;
	}
}

static void	update_weapon_swing(t_data *data)
{
	if (!data->mlx.player.swinging)
		return ;
	data->mlx.player.swing_frame++;
	if (data->mlx.player.swing_frame >= WEAPON_SWING_FRAMES)
	{
		data->mlx.player.swing_frame = 0;
		data->mlx.player.swinging = 0;
	}
}

static void	update_weapon_idle(t_data *data)
{
	if (data->mlx.player.swinging)
		return ;
	data->mlx.player.idle_tick++;
	if (data->mlx.player.idle_tick < WEAPON_IDLE_DELAY)
		return ;
	data->mlx.player.idle_tick = 0;
	data->mlx.player.idle_frame++;
	if (data->mlx.player.idle_frame >= WEAPON_FRAMES)
		data->mlx.player.idle_frame = 0;
}

// renders one frame of the game
void	render_frame(t_data *data)
{
	clear_image(data);
	update_jump(data);
	update_doors(data);
	draw_img_ray(data);
	draw_weapon(data);
	update_weapon_swing(data);
	update_weapon_idle(data);
	draw_minimap(data);
	draw_player(data);
}
