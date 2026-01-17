/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphical.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 14:22:32 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:09:39 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GRAPHICAL_H
# define GRAPHICAL_H

# include "MLX42/MLX42.h"
# include <stdint.h>

// hardcoded width and height of the game window also used for the image
# define WIDTH 1920
# define HEIGHT 1080

# define INIT_SUCCED 1
# define INIT_FAILED 0

# define BLOCK_SIZE 16
# define MINIMAP_SCALE 0.5
# define MINIMAP_BLOCK_SIZE (BLOCK_SIZE / MINIMAP_SCALE)
# define MINIMAP_VIEW_WIDTH 256
# define MINIMAP_VIEW_HEIGHT 256
# define JUMP_VEL 24.0
# define JUMP_GRAVITY 1
# define JUMP_MAX (HEIGHT / 2)
# define MOUSE_SENS 0.0004
# define FLOOR_TEX_REPEAT_X 1
# define FLOOR_TEX_REPEAT_Y 1
# define WEAPON_FRAMES 4
# define DOOR_FRAMES 8
# define DOOR_OVERLAYS 4
# define DOOR_ANIM_DELAY 6
# define DOOR_CLOSED '2'
# define DOOR_OPENING '3'
# define DOOR_LAST '9'
# define DOOR_STATE_CLOSED 0
# define DOOR_STATE_OPENING 1
# define DOOR_STATE_OPEN 2
# define DOOR_STATE_CLOSING 3
# define DOOR_SPEED 0.04
# define WEAPON_OFFSET_X 120
# define WEAPON_OFFSET_Y 100
# define WEAPON_SCALE 50
# define WEAPON_SWING_FRAMES 8
# define WEAPON_SWING_MAX_X -60
# define WEAPON_SWING_MAX_Y -80
# define WEAPON_IDLE_DELAY 8
# define WEAPON_HIT_RANGE (BLOCK_SIZE * 0.8)
# define WEAPON_HIT_DOT_MIN 0.5
# define ZOMBIE_FRAMES 8
# define ZOMBIE_DIRS 8
# define ZOMBIE_ANIM_DELAY 6
# define ZOMBIE_PATH_DELAY 8
# define ZOMBIE_SPEED 0.45
# define ZOMBIE_SCALE 0.8
# define ZOMBIE_RADIUS (BLOCK_SIZE * 0.2)
# define ZOMBIE_KNOCKBACK_TILES 1.0
# define ZOMBIE_HITS_TO_KILL 3
# define ZOMBIE_DEATH_FRAMES 5
# define ZOMBIE_DEATH_ANIM_DELAY 6
# define ZOMBIE_DESPAWN_DELAY 60
# define ZOMBIE_JUMP_MIN_DIST 0.8
# define ZOMBIE_Y_OFFSET 42
# define ZOMBIE_BOB_AMPLITUDE 1
# define ZOMBIE_BOB_SPEED 0.2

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
	double				field_of_view;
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
	uint32_t			marker_color;
	char				start_view_direction;
	double				radius;
	double				pi;
	double				jump_offset;
	double				jump_vel;
	int					jumping;
	int					jump_pressed;
	int					swing_frame;
	int					swinging;
	int					swing_pressed;
	int					idle_frame;
	int					idle_tick;
	int					door_pressed;
	double				mouse_x;
	double				mouse_y;
	int					mouse_init;
	int					mouse_locked;
	int					mouse_toggle;
}						t_player;

typedef struct s_img
{
	mlx_image_t			*img;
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

// prototype of main data struct
typedef struct s_data	t_data;

typedef struct s_zombie
{
	double				center_x;
	double				center_y;
	double				speed;
	double				radius;
	int					frame;
	int					anim_tick;
	int					dir;
	int					active;
	int					hits;
	int					dying;
	int					death_frame;
	int					death_tick;
	int					death_done;
	int					path_tick;
	int					target_x;
	int					target_y;
	int					last_player_x;
	int					last_player_y;
	double				bob_phase;
	int					dist_size;
	int					*dist;
	int					*queue;
}						t_zombie;

typedef struct s_zombie_bfs
{
	t_data				*data;
	t_zombie			*z;
	int					width;
	int					size;
	int					head;
	int					tail;
}						t_zombie_bfs;

typedef struct s_zombie_pick
{
	int					base_x;
	int					base_y;
	int					width;
	int					idx;
	int					best_dist;
}						t_zombie_pick;

typedef struct s_zombie_step
{
	double				dx;
	double				dy;
	double				dist;
	double				step;
}						t_zombie_step;

typedef struct s_zombie_knock
{
	double				dir_x;
	double				dir_y;
	double				remaining;
	double				step;
	double				move;
	double				next_x;
	double				next_y;
	double				cur_x;
	double				cur_y;
}						t_zombie_knock;

typedef struct s_zombie_hit
{
	double				dx;
	double				dy;
	double				dist;
	double				dist2;
	double				dot;
}						t_zombie_hit;

typedef struct s_zombie_draw
{
	t_data				*data;
	t_zombie			*z;
	mlx_texture_t		*tex;
	const uint8_t		*pix;
	double				sprite_x;
	double				sprite_y;
	double				transform_x;
	double				transform_y;
	int					screen_x;
	int					sprite_h;
	int					sprite_w;
	int					start_x;
	int					end_x;
	int					start_y;
	int					end_y;
	int					jump_offset;
	int					bob;
	int					y_offset;
}						t_zombie_draw;

typedef struct s_zombie_tex_paths
{
	const char			*walk[ZOMBIE_DIRS][ZOMBIE_FRAMES];
	const char			*dead[ZOMBIE_DEATH_FRAMES];
}						t_zombie_tex_paths;

typedef struct s_raycol
{
	t_data				*data;
	mlx_image_t			*img;
	int					x;
	double				camera_x;
	double				ray_dir_x;
	double				ray_dir_y;
	double				dist;
	int					side;
	int					jump_offset;
	uint32_t			color;
	int					skip_alpha;
	int					map_x;
	int					map_y;
	int					door_count;
	int					door_side_list[DOOR_OVERLAYS];
	int					door_map_x_list[DOOR_OVERLAYS];
	int					door_map_y_list[DOOR_OVERLAYS];
	double				door_dist_list[DOOR_OVERLAYS];
}						t_raycol;

typedef struct s_floorcast
{
	int					width;
	int					height;
	int					y;
	int					split;
	int					*wall_ends;
	const uint8_t		*tex;
	int					tex_w;
	int					tex_h;
	double				ray_x0;
	double				ray_y0;
	double				ray_x1;
	double				ray_y1;
	double				row_dist;
	double				step_x;
	double				step_y;
	double				floor_x;
	double				floor_y;
}						t_floorcast;

typedef struct s_walltex
{
	const uint8_t		*tex;
	int					tex_w;
	int					tex_h;
	int					tex_x;
	double				step;
	double				tex_pos;
}						t_walltex;

typedef struct s_weapon_draw
{
	t_data				*data;
	mlx_texture_t		*tex;
	int					off_x;
	int					off_y;
	int					draw_w;
	int					draw_h;
}						t_weapon_draw;

// graphical env data;
typedef struct s_mlx
{
	mlx_t				*mlx;
	int					win_width;
	int					win_height;
	t_player			player;
	t_img				minimap;
	t_img				world;
	char				*north_xpm_path;
	char				*south_xpm_path;
	char				*west_xpm_path;
	char				*east_xpm_path;
	char				*floor_xpm_path;
	char				*sky_xpm_path;
	uint32_t			floor_colour;
	uint32_t			ceiling_colour;
	xpm_t				*north_xpm;
	xpm_t				*south_xpm;
	xpm_t				*west_xpm;
	xpm_t				*east_xpm;
	xpm_t				*floor_xpm;
	xpm_t				*sky_xpm;
	mlx_texture_t		*weapon_tex[WEAPON_FRAMES];
	mlx_texture_t		*zombie_tex[ZOMBIE_DIRS][ZOMBIE_FRAMES];
	mlx_texture_t		*zombie_dead_tex[ZOMBIE_DEATH_FRAMES];
	xpm_t				*door_xpm[DOOR_FRAMES];
	int					*wall_ends;
	int					*door_hits;
	int					*door_side;
	int					*door_map_x;
	int					*door_map_y;
	double				*door_dist;
	double				*zbuffer;
	int					door_anim_tick;
	t_zombie			zombie;

}						t_mlx;

// initializes mlx, images, and main loop
int32_t					mlx_start(t_data *data);

// control
// per-frame input hook
void					ft_hook(void *param);
// rotates player from key input
void					ft_rotate_player(t_data *data);
// moves player from key input
void					ft_move_player(t_data *data);
// handles misc key input
void					ft_mlx(t_data *data);
void					handle_exit(t_data *data);
void					handle_mouse_toggle(t_data *data);
void					handle_jump(t_data *data);
void					handle_swing(t_data *data);
void					handle_door(t_data *data);
// initializes mouse look hooks
void					init_mouse_hooks(t_data *data);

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
// loads floor texture
int						load_floor_tex(t_data *data);
// loads sky texture
int						load_sky_tex(t_data *data);
// loads weapon texture
int						load_weapon_tex(t_data *data);
// loads zombie textures
void					zombie_init_paths(t_zombie_tex_paths *paths);
void					zombie_clear_textures(t_data *data);
int						load_zombie_textures(t_data *data);
// frees zombie textures
void					cleanup_zombie_textures(t_data *data);
// loads door textures
int						load_door_textures(t_data *data);
// frees wall textures
void					cleanup_wall_tex(t_data *data);
// frees world textures
void					cleanup_world_tex(t_data *data);
// loads one wall texture
int						load_wall_tex(xpm_t **dst, const char *path,
							const char *label);
// loads all wall textures
int						load_wall_textures(t_data *data);
// allocates wall end buffer
int						alloc_wall_ends(t_data *data);
// places minimap image on window
int32_t					place_minimap_on_window(t_data *data);
// places world image on window
int32_t					place_world_on_window(t_data *data);

// prints fps once per second
void					get_fps_info(void);
void					clear_image(t_data *data);
void					update_jump(t_data *data);
void					update_weapon_swing(t_data *data);
void					update_weapon_idle(t_data *data);
// renders one frame
void					render_frame(t_data *data);

// draws the minimap
void					draw_minimap(t_data *data);
// updates minimap view offsets
void					update_minimap_view(t_data *data);
// initializes player if not set
void					init_player_if_needed(t_data *data);
// initializes zombie if present
void					init_zombie(t_data *data);
void					zombie_reset_all(t_zombie *z);
int						zombie_find_spawn(t_data *data, int *out_x, int *out_y);
void					zombie_alloc_buffers(t_data *data, t_zombie *z);
// frees zombie buffers
void					free_zombie(t_data *data);
// gets the horizon split
int						get_horizon_split(t_data *data);
// clears world image and draws the sky
void					clear_world_image(t_data *data);
// returns sky color
uint32_t				get_sky_color(t_data *data);
// returns sky texture color for given pixel
uint32_t				get_sky_tex_color(t_data *data, int x, int y);
// fills sky pixels above horizon
void					fill_sky(t_data *data, uint32_t *buf, int split);
// resets wall end markers for floor drawing
void					reset_wall_ends(t_data *data);
// draws textured floor with floor casting
void					draw_floor_texture(t_data *data, uint32_t *buf,
							int split);
// draws solid floor when texture is missing
void					draw_floor_fallback(t_data *data, uint32_t *buf,
							int split);
// draws weapon overlay
void					draw_weapon(t_data *data);
int						weapon_frame(t_data *data);
void					weapon_init_draw(t_weapon_draw *wd, t_data *data,
							mlx_texture_t *tex);
void					weapon_draw_pixels(t_weapon_draw *wd);
// draws zombie sprite overlay
void					draw_zombie_sprite(t_data *data);
int						zombie_draw_pick_texture(t_zombie_draw *dr);
int						zombie_draw_project(t_zombie_draw *dr);
int						zombie_draw_size(t_zombie_draw *dr);
void					zombie_draw_offsets(t_zombie_draw *dr);
void					zombie_draw_limits(t_zombie_draw *dr);
void					zombie_draw_column(t_zombie_draw *dr, int stripe);
void					zombie_draw_stripes(t_zombie_draw *dr);
// draws zombie marker on minimap
void					draw_zombie_minimap(t_data *data);
// draws open doors over the world
void					draw_door_overlay(t_data *data);
void					draw_door_column(t_data *data, int x);
void					door_overlay_init_raycol(t_data *data, t_raycol *rc,
							int x, int i);
int						door_slice_end(t_data *data, t_raycol *rc, int start,
							int end);
// initializes door state tables
int						init_doors(t_data *data);
// frees door state tables
void					free_doors(t_data *data);
// updates door animation frames
void					update_doors(t_data *data);
// returns door state at map cell
int						door_state(t_data *data, int map_x, int map_y);
// sets door state at map cell
void					set_door_state(t_data *data, int map_x, int map_y,
							int state);
// returns door offset at map cell
double					door_offset(t_data *data, int map_x, int map_y);
// sets door offset at map cell
void					set_door_offset(t_data *data, int map_x, int map_y,
							double offset);
// returns texture color for current floor position
uint32_t				floor_tex_color(t_floorcast *fc);
// draws one ray column
void					draw_column_at(t_data *data, mlx_image_t *img, int x);
void					init_raycol(t_data *data, mlx_image_t *img,
							t_raycol *rc, int x);
int						ray_jump_offset(t_data *data, double dist);
int						ray_slice_limits(t_raycol *rc, int *start, int *end);
void					ray_draw_column(t_raycol *rc);
void					ray_store_depth_buffer(t_data *data, t_raycol *rc,
							int x);
void					ray_store_door_hits(t_data *data, t_raycol *rc, int x);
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
// checks if movement is blocked
int						player_is_blocked(t_data *data, double x, double y);
// attempts a movement with collision checks
void					try_move(t_data *data, double next_x, double next_y);

// updates zombie behavior
void					update_zombie(t_data *data);
// applies zombie hit/knockback on weapon swing
void					zombie_try_hit(t_data *data);

int						zombie_tile_walkable(t_data *data, int map_x,
							int map_y);
void					zombie_build_distance_map(t_data *data, t_zombie *z,
							int start_x, int start_y);
int						zombie_pick_next_tile(t_data *data, t_zombie *z,
							int map_x, int map_y);
int						zombie_move_to_tile(t_data *data, t_zombie *z,
							int tile_x, int tile_y);
int						zombie_move_towards(t_data *data, t_zombie *z,
							double target_x, double target_y);
int						zombie_blocked(t_data *data, t_zombie *z, double x,
							double y);
void					zombie_knockback(t_data *data, t_zombie *z,
							double dir_x, double dir_y);
void					zombie_update_anim(t_zombie *z);
void					zombie_update_death(t_zombie *z);
void					zombie_update_despawn(t_zombie *z);
void					zombie_start_death(t_zombie *z);
int						zombie_at_player_radius(t_data *data, t_zombie *z);

// rotates player left
void					rotate_left(t_data *data, double old_dir_x,
							double old_plane_x, double rot);
// rotates player right
void					rotate_right(t_data *data, double old_dir_x,
							double old_plane_x, double rot);

// draws raycasted world
void					draw_img_ray(t_data *data);
// casts a ray with dda
double					cast_ray_dda(t_data *data, t_raycol *rc);
int						ray_step_cell(t_data *data, t_raycol *rc, t_ray *r);
double					ray_finish(t_raycol *rc, t_ray *r);
double					ray_dist(t_ray *r);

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
