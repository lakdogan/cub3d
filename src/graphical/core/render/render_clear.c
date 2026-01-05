
#include "cub3d.h"
#include "graphical.h"

// clear_image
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
