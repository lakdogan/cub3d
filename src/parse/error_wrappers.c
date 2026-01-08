/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_wrappers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:59:27 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/08 17:13:04 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_mlx_data(t_data *data)
{
	printf("ERROR: Map Anomoly detected, exiting program...\n");
	free_textures(data);
	free_map_grid(data);
	exit(EXIT_SUCCESS);
}

void	free_line_close_fd(char *line, int fd)
{
	printf("ERROR: Map Anomoly detected, exiting program...\n");
	free(line);
	close(fd);
	exit (EXIT_SUCCESS);
}

void	free_filepath_line_fd(char *filepath, char *line, int fd)
{
	printf("ERROR: Map Anomoly detected, exiting program...\n");
	free(filepath);
	free(line);
	close(fd);
	exit (EXIT_SUCCESS);
}
