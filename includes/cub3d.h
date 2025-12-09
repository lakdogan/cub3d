/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:33 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/09 15:15:24 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <stdio.h>
# include <mlx.h>
# include <fcntl.h>
# include <libft.h>

/**
 * @note This version of @param s_textures is void because mlx needs to render as a void *
 */
typedef struct s_textures
{
	void *north;
	void *south;
	void *east;
	void *west;
	void *floor;
	void *ceiling;
} t_textures;

/**
 * @param grid will be read by raycaster as map.grid[x][y] coordinate to 
 * check for walls in 2d arry
 */
typedef struct s_map
{
	char **grid;
	int width;
	int height;
} t_map;

/**
 * double gives better tile movement compared to int. 
 */
typedef struct s_player
{
	float x;
	float y;
	char direction;
} t_player;

typedef struct s_data
{
	void *mlx;
	void *window;
	t_textures textures;
	t_player player;
	t_map map;
}	t_data;

/**
 * parsing.c - Handle argument parsing and error validation.
 */
int 	handle_arguments(int argc, char *argv[]);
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
int 	validate_texture_path(char *input, t_data *data);
void 	validate_map_integrity(char *fd, t_data *data);
int 	is_map(char *line); //test
int 	count_lines(char *filepath); //test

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
void	DEBUG_free_textures(t_data *data);
void 	DEBUG_print_data_structs(t_data *data);
void 	DEBUG_free_map_grid(t_data *data);
void	DEBUG_print_map(t_data *data);



#endif