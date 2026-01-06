/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:33 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/06 16:47:59 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "garbage_collector.h"
# include "graphical.h"

# define WIN_WIDTH 1600
# define WIN_HEIGHT 900
# define ESC_KEY 65307

// init constants
# define INITIALIZATION_SUCCEED 0

// error handling constants works well with the int error in the main struct
# define ERROR 420
# define INVALID_ARGUMENT_COUNT 1
# define INVALID_PATH 2
# define INVALID_MAP 3
# define USAGE "ERROR: try ./cub3d maps/test.cub\n"

// constants for the validation which the integer data.validation_case will use,
//	so we can recall the main validation function and continue processing
# define VALIDATE_ARGC 0
# define NEXT 1
# define CASE_VALIDATION_PASSED 0
# define VALID 2


/**
 * double gives better tile movement compared to int. 
 */
// typedef struct s_player
// {
// 	float x;
// 	float y;
// 	float speed;
// 	char  direction;
// } t_player;

# include "graphical.h"
/**

	* @note This version of @param s_textures is void because mlx needs to render
	* as a void
	*
 */
typedef struct s_textures
{
	char		*north;
	char		*south;
	char		*east;
	char		*west;
	char 		*floor;
	char		*ceiling;
}				t_textures;

/**
 * @param grid will be read by raycaster as map.grid[x][y] coordinate to
 * check for walls in 2d arry
 */
typedef struct s_map
{
	char		**grid;
	int			width;
	int			height;
	char		*door_state;
	double		*door_offset;
}				t_map;

typedef struct s_data
{
	t_mlx mlx;
	t_textures textures;
	t_player player;
	t_map map;
}	t_data;

/**
 * parsing.c - Handle argument parsing and error validation.
 */
int		handle_arguments(int argc, char *argv[], t_data *data);
int 	check_cub_extension(char *filepath);
int 	check_argc(int argc);
int		check_argv(char *filepath);
void 	parse_map_grid(char *filepath, t_data *data);

/**
 * player.c
 */
void store_start_location(int x, int y, t_data *data);
int find_player(t_data *data);

/**
 * validate.c - Check if map has correct bounds and formatting.
 */
int 	validate_texture_path(char *filepath, t_data *data);
void 	validate_map_integrity(char *fd, t_data *data);
int 	is_map(char *line); //test
int 	count_lines(char *filepath); //test
int		get_map_width(char **grid);

/**
 * parsing_wrappers.c - just saving some lines by wrapping the exit logic.
 * basically an error.c wrapper file im using to stay within norm func sizes.
 */
int 	open_file_wrapper(char *filepath);
int 	filepath_wrapper(char *filepath);
int 	extension_wrapper(char *filepath);
int 	protect_line(char *line, int fd);


/**
 * utils.c - Free functions for textures.
 */
void	free_textures(t_data *data);
void 	print_data_structs(t_data *data);
void 	free_map_grid(t_data *data);
void	print_map(t_data *data);

int	validate_texture_path(char *filepath, t_data *data);
int	validate_wall_textures(int fd, t_data *data);


#endif
