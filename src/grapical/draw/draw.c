#include "graphical.h"
#include "cub3d.h"


void draw_square(void *param)
{
    t_data *data = param;
    mlx_image_t *img = data->mlx.frame.img;
    uint32_t *pixels = (uint32_t *)img->pixels;

    int size = 10;

    // player position: 
    int x = (int)data->mlx.player.x;
    int y = (int)data->mlx.player.y;

    int yy;
    int xx;

    // player colour:
    uint32_t color = ft_pixel(255, 0, 0, 255);
  
    yy = 0;
    while (yy < size)
    {
        xx = 0;
        while (xx < size)
        {
          
            int px = x + xx;
            int py = y + yy;

            // if statements handles player out of image cases
            if (px < 0 || px >= (int)img->width) // if out of map in WEST or EAST then trigger this
            {
                xx++;
                printf("OUT OF MAP !!!!!"); // TODO : MAP COLISION HANDLING
                continue;
            }
            if (py < 0 || py >= (int)img->height) // if out of map in NORTH or SOUTH then trigger this
            {
                xx++;
                printf ("TURN BAAAAACK!!!");
                continue;
            }

            pixels[py * img->width + px] = color;
            xx++;
        }
        yy++;
    }
}

// ft_pixel(255, 0, 0, 255)   // red
// ft_pixel(0, 255, 0, 255)   // green
// ft_pixel(0, 0, 255, 255)   // blue
// ft_pixel(255, 255, 255, 255) // white