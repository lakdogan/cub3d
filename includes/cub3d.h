/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:33 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/07 12:30:31 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "MLX42/MLX42.h"
# include "garbage_collector.h"
# include "graphical.h"
# include <fcntl.h>
# include <libft.h>
# include <stdio.h>
# include <stdlib.h>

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

	* @note This version of @param s_textures is void because mlx needs to render as a void
	*
 */
typedef struct s_textures
{
	void		*north;
	void		*south;
	void		*east;
	void		*west;
	void		*floor;
	void		*ceiling;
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
}				t_map;

typedef struct s_data
{
	int			error;
	int			validation_case;
	int			argc;
	char		*map_path_string;
	t_gc		*gc;
	t_textures	textures;
	t_map		map;
	t_mlx		mlx;
}				t_data;

/**
 * window.c
 * very basic mlx from fractal project that opens a window of a pre
 * defined size. makes a hook to handle inputs and call
 * a safe close window function that frees mem
 * also we need a window init functino here.
 */
int				handle_keypress(int keycode, t_data *data);
int				handle_close(t_data *data);
int				init_window(t_data *data);

/**
 * parsing.c - Handle argument parsing and error validation.
 */
int				parse_map_path_string(t_data *data);
int				validate_map(t_data *data);

/**
 * functions for the inits
 */
int				init_data(t_data *data, int argc, char **argv);

/**
 * functions for validations
 */
int				validation(t_data *data);

/**
 * dispatcher function to send specific error messages
 */
void			send_error_msg(t_data *data);

#endif