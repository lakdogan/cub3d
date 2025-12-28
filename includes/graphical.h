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
# define JUMP_VEL 6.0
# define JUMP_GRAVITY 0.3
# define JUMP_MAX (HEIGHT / 6.0)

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
	double				jump_offset;
	double				jump_vel;
	int					jumping;
	int					jump_pressed;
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

typedef struct s_vline
{
	mlx_image_t			*img;
	int					x;
	int					start;
	int					end;
	uint32_t			color;
}						t_vline;

typedef struct s_raycol
{
	mlx_image_t			*img;
	int					x;
	double				camera_x;
	double				ray_dir_x;
	double				ray_dir_y;
	double				dist;
	int					side;
	int					jump_offset;
	uint32_t			color;
}						t_raycol;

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

// initializes mlx, images, and main loop
int32_t					mlx_start(t_data *data);

// control
// per-frame input hook
void					ft_hook(void *param);

// draws player on minimap
void					draw_player(t_data *data);

// packs rgba into one pixel
uint32_t				ft_pixel(uint8_t r, uint8_t g, uint8_t b, uint8_t a);

// initializes player defaults
void					init_player(t_data *data);

// main loop callback
void					game_loop(void *param);

// initializes mlx window
int32_t					init_mlx_window(t_data *data);
// creates minimap image
int32_t					init_mlx_minimap_image(t_data *data);
// creates world image
int						init_mlx_world_image(t_data *data);
// places minimap image on window
int32_t					place_minimap_on_window(t_data *data);
// places world image on window
int32_t					place_world_on_window(t_data *data);

// prints fps once per second
void					get_fps_info(void);
// renders one frame
void					render_frame(t_data *data);

// draws the minimap
void					draw_minimap(t_data *data);
// updates minimap view offsets
void					update_minimap_view(t_data *data);
// initializes player if not set
void					init_player_if_needed(t_data *data);
// clears world image with floor and ceiling
void					clear_world_image(t_data *data);
// draws one ray column
void					draw_column_at(t_data *data, mlx_image_t *img, int x);
// sets one pixel with bounds check
void					put_pixel(mlx_image_t *img, int x, int y,
							uint32_t color);

// player movement calculations
// moves player forward
void					move_forwards(t_data *data);
// moves player backward
void					move_backwards(t_data *data);
// moves player left
void					move_left_sideways(t_data *data);
// moves player right
void					move_right_sideways(t_data *data);
// attempts a movement with collision checks
void					try_move(t_data *data, double next_x, double next_y);

// rotates player left
void					rotate_left(t_data *data, double old_dir_x,
							double old_plane_x, double rot);
// rotates player right
void					rotate_right(t_data *data, double old_dir_x,
							double old_plane_x, double rot);

// draws debug rays
void					draw_first_ray(t_data *data);
// draws raycasted world
void					draw_img_ray(t_data *data);
// casts a ray with dda
double					cast_ray_dda(t_data *data, double ray_dir_x,
							double ray_dir_y, int *side);
// draws a line with bresenham
void					draw_line_bresenham(t_line *l);

// initializes dda ray data
void					ray_init(t_data *data, t_ray *r, double ray_dir_x,
							double ray_dir_y);

// checks bounds for map coordinates
int						in_bounds(t_data *data, int map_x, int map_y);
// checks a map cell for a wall
int						is_wall_at(t_data *data, int map_x, int map_y);
// checks if a world position hits a wall
int						is_wall(t_data *data, double px, double py);
#endif
