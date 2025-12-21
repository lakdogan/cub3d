#ifndef GRAPHICAL_H
# define GRAPHICAL_H

# include "MLX42/MLX42.h"
# include "garbage_collector.h"
# include <math.h>
# include <stdbool.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>

// hardcoded width and height of the game window also used for the image
# define WIDTH 512
# define HEIGHT 512

# define INIT_SUCCED 1
# define INIT_FAILED 0

# define BLOCK_SIZE 64

# define NORTH 'N'
# define EAST 'E'
# define SOUTH 'S'
# define WEST 'W'

// player data
typedef struct s_player
{
	double				center_x;
	double				center_y;
	double				dir_x;
	double				dir_y;
	double				angle;
	double				plane_x;
	double				plane_y;
	double				rotation_speed;
	int					pixel_x;
	int					pixel_y;
	double				speed;
	int					already_initialized;
	uint32_t			color;
	double				view_direction_marker_x;
	double				view_direction_marker_y;
	uint32_t			marker_color;
	int					marker_printed;
	char				start_view_direction;
	double				radius;
	double				pi;
}						t_player;

// img / map data
typedef struct s_img
{
	mlx_image_t			*img;
	int					width;
	int					height;
	double				posX;
	double				posY;
}						t_img;

// graphical env data;
typedef struct s_mlx
{
	mlx_t				*mlx;
	int					win_width;
	int					win_height;
	t_player			player;
	t_img				frame;
	double				dx;
	double				dy;
	double				err;

}						t_mlx;

// prototype of main data struct
typedef struct s_data	t_data;

// inits mlx, img, loads window, puts image, 	runs the loops
int32_t					mlx_start(t_data *data);

// control
// movement hooks aswd
void					ft_hook(void *param);

// draw player
void					draw_player(t_data *data);

uint32_t				ft_pixel(uint8_t r, uint8_t g, uint8_t b, uint8_t a);

// intis player starting location by x and y && movement speed
void					init_player(t_data *data);

// loop
void					game_loop(void *param);
// redraws player depending on the movement control hooks

int32_t					init_mlx_window(t_data *data);
int32_t					init_mlx_image(t_data *data);
int32_t					place_image_on_window(t_data *data);

void					get_fps_info(void);
void					render_frame(t_data *data);

void					draw_scene(t_data *data);
void					put_pixel(mlx_image_t *img, int x, int y,
							uint32_t color);

// player movement calculations
// moving player along the dir value
void					move_forwards(t_data *data);
void					move_backwards(t_data *data);
// moving player along the plane value
void					move_left_sideways(t_data *data);
void					move_right_sideways(t_data *data);

// player rotation calculations (changing dir and plane values)
void					rotate_left(t_data *data, double old_dir_x,
							double old_plane_x, double rot);
void					rotate_right(t_data *data, double old_dir_x,
							double old_plane_x, double rot);

#endif
