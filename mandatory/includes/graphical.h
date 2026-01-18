/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   graphical.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/04 14:22:32 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/18 12:10:00 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GRAPHICAL_H
# define GRAPHICAL_H

# include "../../MLX42/include/MLX42/MLX42.h"
# include <stdint.h>

# define WIDTH 1920
# define HEIGHT 1080

# define INIT_SUCCED 1
# define INIT_FAILED 0

# define BLOCK_SIZE 16

# define NORTH 'N'
# define EAST 'E'
# define SOUTH 'S'
# define WEST 'W'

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
	double				speed;
	int					already_initialized;
	char				start_view_direction;
	double				pi;
}						t_player;

typedef struct s_img
{
	mlx_image_t			*img;
	double				posx;
	double				posy;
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

typedef struct s_data	t_data;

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
}						t_raycol;

typedef struct s_walltex
{
	const uint8_t		*tex;
	int					tex_w;
	int					tex_h;
	int					tex_x;
	double				step;
	double				tex_pos;
}						t_walltex;

typedef struct s_mlx
{
	mlx_t				*mlx;
	t_player			player;
	t_img				world;
	char				*north_xpm_path;
	char				*south_xpm_path;
	char				*west_xpm_path;
	char				*east_xpm_path;
	uint32_t			floor_colour;
	uint32_t			ceiling_colour;
	xpm_t				*north_xpm;
	xpm_t				*south_xpm;
	xpm_t				*west_xpm;
	xpm_t				*east_xpm;
	int					*wall_ends;
}						t_mlx;

int32_t					mlx_start(t_data *data);

void					ft_hook(void *param);
void					ft_rotate_player(t_data *data);
void					ft_move_player(t_data *data);
void					ft_mlx(t_data *data);
void					handle_exit(t_data *data);

uint32_t				ft_pixel(uint8_t r, uint8_t g, uint8_t b, uint8_t a);

void					init_player(t_data *data);
void					init_player_if_needed(t_data *data);

void					game_loop(void *param);

int32_t					init_mlx_window(t_data *data);
int						init_mlx_world_image(t_data *data);
void					cleanup_wall_tex(t_data *data);
void					cleanup_world_tex(t_data *data);
int						load_wall_tex(xpm_t **dst, const char *path,
							const char *label);
int						load_wall_textures(t_data *data);
int						alloc_wall_ends(t_data *data);
int32_t					place_world_on_window(t_data *data);

int						get_horizon_split(t_data *data);
void					clear_world_image(t_data *data);
uint32_t				get_sky_color(t_data *data);
void					fill_sky(t_data *data, uint32_t *buf, int split);
void					reset_wall_ends(t_data *data);

void					render_frame(t_data *data);

void					draw_img_ray(t_data *data);
void					draw_column_at(t_data *data, mlx_image_t *img, int x);
void					init_raycol(t_data *data, mlx_image_t *img,
							t_raycol *rc, int x);
int						ray_slice_limits(t_raycol *rc, int *start, int *end);
void					ray_draw_column(t_raycol *rc);
void					put_pixel(mlx_image_t *img, int x, int y,
							uint32_t color);

void					move_forwards(t_data *data);
void					move_backwards(t_data *data);
void					move_left_sideways(t_data *data);
void					move_right_sideways(t_data *data);
void					try_move(t_data *data, double next_x, double next_y);

void					rotate_left(t_data *data, double old_dir_x,
							double old_plane_x, double rot);
void					rotate_right(t_data *data, double old_dir_x,
							double old_plane_x, double rot);

double					cast_ray_dda(t_data *data, t_raycol *rc);
int						ray_step_cell(t_data *data, t_raycol *rc, t_ray *r);
double					ray_finish(t_raycol *rc, t_ray *r);
double					ray_dist(t_ray *r);
void					ray_init(t_data *data, t_ray *r, double ray_dir_x,
							double ray_dir_y);

int						in_bounds(t_data *data, int map_x, int map_y);
int						is_wall_at(t_data *data, int map_x, int map_y);
int						is_wall(t_data *data, double px, double py);

#endif
