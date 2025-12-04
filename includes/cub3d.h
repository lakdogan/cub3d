/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:33 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/04 19:29:40 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <stdio.h>
# include <mlx.h>
# include <fcntl.h>
# include <libft.h>

# define WIN_WIDTH 1600
# define WIN_HEIGHT 900
# define ESC_KEY 65307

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

typedef struct s_data
{
	void	*mlx;
	void	*window;
	t_textures textures;
	t_map map;
}	t_data;

/**
 * window.c
 * very basic mlx from fractal project that opens a window of a pre
 * defined size. makes a hook to handle inputs and call 
 * a safe close window function that frees mem
 * also we need a window init functino here.
 */
int		handle_keypress(int keycode, t_data *data);
int		handle_close(t_data *data);
int		init_window(t_data *data);

/**
 * parsing.c - Handle argument parsing and error validation.
 */
int parse_input(char *input);
void validate_map(char *input, t_data *data);

#endif