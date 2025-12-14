#include "graphical.h"
#include "cub3d.h"
//px < 0 || px >= (int)img->width
uint32_t    x_map_boundaries_exceeded(t_data *data, float *x)
{
    if (data->mlx.player.curr_x < 0 || data->mlx.player.curr_x >= data->mlx.frame.width)
    {
        x++;
                printf("OUT OF MAP !!!!!"); // TODO : MAP COLISION HANDLING
                return (1);
    }
    return (0);

}

//if (py < 0 || py >= (int)img->height)  
// @TODO: FOR Y AND X BOUNDARY CHECK TO MAP INSTEAD OF IMG
uint32_t    y_map_boundaries_exceeded(t_data *data, float *y)
{
    if (data->mlx.player.curr_y < 0 || data->mlx.player.curr_y >= data->mlx.frame.height)
    {
        y++;
                printf ("TURN BAAAAACK!!!");
                return (1);
    }
    return (0);
}

void    draw_player(void *param)
{
    t_data *data;
    float y;
    float x;

    data = param;
    y = 0;
    while(y < data->mlx.player.size)
    {
        x = 0;
        while(x < data->mlx.player.size)
        {
            data->mlx.player.curr_x = data->mlx.player.start_x + x;
            data->mlx.player.curr_y = data->mlx.player.start_y + y;
            if (x_map_boundaries_exceeded(data, &x))
                continue;
            if (y_map_boundaries_exceeded(data, &y))
                continue;
           // pixels[py * img->width + px] = color; // @todo: finish the new draw player refactoring
           data->mlx.frame.img->pixels[(int)data->mlx.player.curr_y * data->mlx.frame.width + data->mlx.player.curr_x] = data->mlx.player.color;
        }
    }

}




void draw_player(void *param)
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