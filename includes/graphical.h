#ifndef GRAPHICAL_H
# define GRAPHICAL_H

# include "MLX42/MLX42.h"
# include "garbage_collector.h"
# include <math.h>
# include <stdbool.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include "cub3d.h"

// hardcoded width and height of the game window also used for the image
# define WIDTH 512
# define HEIGHT 512

// player data
// typedef struct s_player 
// {
// 	float					x;
// 	float					y;
// 	float				speed;
// }						t_player;

// img / map data
typedef struct s_img
{
	mlx_image_t			*img;
	int					width;
	int					height;
}						t_img;

// graphical env data;
typedef struct s_mlx
{
	mlx_t				*mlx;
	int					win_width;
	int					win_height;
    t_player            player;
	t_img				frame;

}						t_mlx;

// prototype of main data struct
typedef struct s_data	t_data;

int32_t					mlx_start(t_data *data); // inits mlx, img, loads window, puts image, runs the loops

// control
void					ft_hook(void *param); // movement hooks aswd

// draw
void					draw_square(void *param); // currently draws the player -- minimap

uint32_t ft_pixel(uint8_t r, uint8_t g, uint8_t b, uint8_t a);  // pixel drawing

void    init_player(t_data *data); // intis player starting location by x and y && movement speed

// loop
void game_loop(void *param); // redraws player depending on the movement control hooks

#endif
