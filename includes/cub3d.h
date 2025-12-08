/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:33 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/08 15:21:07 by dabierma         ###   ########.fr       */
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

typedef struct s_data
{
	void *mlx;
	void *window;
	t_textures textures;
	t_map map;
}	t_data;

/**
 * parsing.c - Handle argument parsing and error validation.
 */
int 	check_argc(int argc);
int		check_argv(char *filepath);


/**
 * validate.c - Check if map has correct bounds and formatting.
 */
int validate_texture_path(char *input, t_data *data);
void validate_map_integrity(char *fd, t_data *data);

/**
 * utils.c - Free functions for textures.
 */
void	free_textures(t_data *data);
void	DEBUG_free_textures(t_data *data);


#endif