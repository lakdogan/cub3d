
#include "cub3d.h"
#include "graphical.h"

// weapon_frame
int	weapon_frame(t_data *data)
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
