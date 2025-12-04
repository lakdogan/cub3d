/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:33 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/04 18:44:50 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdlib.h>
# include <stdio.h>
# include <mlx.h>
# include <fcntl.h>

# define WIN_WIDTH 1600
# define WIN_HEIGHT 900
# define ESC_KEY 65307

typedef struct s_data
{
	void	*mlx;
	void	*window;
	t_textures textures;
	t_map map;
}	t_data;

typedef struct s_textures
{
	void *north;
	void *south;
	void *east;
	void *west;
	void *floor;
	void *ceiling;
} t_textures;

typedef struct s_map
{
	char **grid; //temp
	int width;
	int height;
} t_map;

/**
 * main.c
 */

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

#endif