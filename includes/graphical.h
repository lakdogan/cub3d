#ifndef GRAPHICAL_H
# define GRAPHICAL_H

# include "MLX42/MLX42.h"
# include <stdint.h>

// hardcoded width and height of the game window also used for the image
# define WIDTH 1920
# define HEIGHT 1080

# define INIT_SUCCED 1
# define INIT_FAILED 0

# define BLOCK_SIZE 32
# define MINIMAP_SCALE 1
# define MINIMAP_BLOCK_SIZE (BLOCK_SIZE / MINIMAP_SCALE)
# define MINIMAP_VIEW_WIDTH 320
# define MINIMAP_VIEW_HEIGHT 240

# define NORTH 'N'
# define EAST 'E'
# define SOUTH 'S'
# define WEST 'W'

# define OFFSET 20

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
	double				field_of_view;
	double				ray_dir_x;
	double				ray_dir_y;
	double				pos_x;
	double				pos_y;

	// temp ray states
	int map_x; // PLAYERS CURRENT TILE POSITION
	int map_y; // PLAYERS CURRENT TILE POSITION
	// end temp ray states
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

typedef struct s_img
{
	mlx_image_t			*img;
	int					width;
	int					height;
	double				posX;
	double				posY;
	int					view_x;
	int					view_y;
	int					tile_size;
}						t_img;

typedef struct s_ray
{
	double				pos_x;
	double				pos_y;
	double				ray_dir_x;
	double				ray_dir_y;
	double				delta_x;
	double				delta_y;
	double				side_x;
	double				side_y;
	int					map_x;
	int					map_y;
	int					step_x;
	int					step_y;
	int					side;
	int					hit;
}						t_ray;

typedef struct s_line
{
	mlx_image_t			*img;
	int					x0;
	int					y0;
	int					x1;
	int					y1;
	int					dx;
	int					dy;
	int					sx;
	int					sy;
	int					err;
	int					e2;
	uint32_t			col;
}						t_line;

// graphical env data;
typedef struct s_mlx
{
	mlx_t				*mlx;
	int					win_width;
	int					win_height;
	t_player			player;
	t_img				minimap;
	t_img				world;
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
int32_t					init_mlx_minimap_image(t_data *data);
int						init_mlx_world_image(t_data *data);
int32_t					place_minimap_on_window(t_data *data);
int32_t					place_world_on_window(t_data *data);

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

// ray
void					draw_first_ray(t_data *data);
void					draw_img_ray(t_data *data);
double					cast_ray_dda(t_data *data, double ray_dir_x,
							double ray_dir_y, int *side);
void					draw_line_bresenham(t_line *l);

void					ray_init(t_data *data, t_ray *r, double ray_dir_x,
							double ray_dir_y);

int						in_bounds(t_data *data, int map_x, int map_y);
int						is_wall_at(t_data *data, int map_x, int map_y);
int						is_wall(t_data *data, double px, double py);
#endif
