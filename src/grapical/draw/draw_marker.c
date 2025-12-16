#include "cub3d.h"
#include "graphical.h"

void    draw_marker(t_data *data)
{
    int     y;
    int     x;
    mlx_image_t *img;

    img = data->mlx.frame.img;
    if (data->mlx.player.start_view_direction == NORTH)
    {
        x = (int)data->mlx.player.start_x + data->mlx.player.size / 2;
        y = (int)data->mlx.player.start_y;
        put_pixel(img, x - 1, y, data->mlx.player.marker_color);
        put_pixel(img, x, y, data->mlx.player.marker_color);
    }
    else if (data->mlx.player.start_view_direction == EAST)
    {
        x = (int)data->mlx.player.start_x + data->mlx.player.size - 1;
        y = (int)data->mlx.player.start_y + data->mlx.player.size / 2;
        put_pixel(img, x, y - 1, data->mlx.player.marker_color);
        put_pixel(img, x, y, data->mlx.player.marker_color);
    }
    else if (data->mlx.player.start_view_direction == SOUTH)
    {
        x = (int)data->mlx.player.start_x + data->mlx.player.size / 2;
        y = (int)data->mlx.player.start_y + data->mlx.player.size - 1;
        put_pixel(img, x - 1, y, data->mlx.player.marker_color);
        put_pixel(img, x, y, data->mlx.player.marker_color);
    }
    else if (data->mlx.player.start_view_direction == WEST)
    {
        x = (int)data->mlx.player.start_x;
        y = (int)data->mlx.player.start_y + data->mlx.player.size / 2;
        put_pixel(img, x, y - 1, data->mlx.player.marker_color);
        put_pixel(img, x, y, data->mlx.player.marker_color);
    }
}
