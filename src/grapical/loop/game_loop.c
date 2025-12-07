#include "cub3d.h"
#include "graphical.h"
// rgb && a (opacity/transparency)
uint32_t ft_pixel(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    return (a << 24 | b << 16 | g << 8 | r);
}


void	game_loop(void *param)
{
	t_data *data = param;

    // ==== FPS variables ====
    static double last_time = 0;
    static int frame_count = 0;

    // ==== Get current time from MLX ====
    double current_time = mlx_get_time();
    frame_count++;

    // ==== Print FPS once per second ====
    if (current_time - last_time >= 1.0)
    {
        printf("FPS: %d\n", frame_count);
        frame_count = 0;
        last_time = current_time;
    }
	uint32_t	i;
	uint32_t	*buf;

	data = param;
	buf = (uint32_t *)data->mlx.frame.img->pixels;
	i = 0;
	// clear the entire image
	while (i < data->mlx.frame.img->width * data->mlx.frame.img->height)
        buf[i++] = ft_pixel(0, 0, 255, 255);
	// draw the player at the updated position
	draw_square(data);
}

// ft_pixel(255, 0, 0, 255)   // red
// ft_pixel(0, 255, 0, 255)   // green
// ft_pixel(0, 0, 255, 255)   // blue
// ft_pixel(255, 255, 255, 255) // white
