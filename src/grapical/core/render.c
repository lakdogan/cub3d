#include "cub3d.h"
#include "graphical.h"

// rgb && a (opacity/transparency)
uint32_t	ft_pixel(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
	return (a << 24 | b << 16 | g << 8 | r);
}

// redraws the image into black
void	clear_image(t_data *data)
{
	uint32_t	i;
	uint32_t	*buf;
	uint32_t	color;

	color = ft_pixel(0, 0, 0, 255);
	buf = (uint32_t *)data->mlx.minimap.img->pixels;
	i = 0;
	while (i < data->mlx.minimap.img->width * data->mlx.minimap.img->height)
		buf[i++] = color;
}

// cleans previsous image and redraws scene & player
void	render_frame(t_data *data)
{
	clear_image(data);
	draw_img_ray(data);
	draw_scene(data);
	draw_player(data);
	draw_first_ray(data);
}
