/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_wrappers_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:59:27 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 19:39:13 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

void	free_gnl_close_fd(int fd)
{
	char	*line;

	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		free(line);
	}
	close(fd);
}

void	free_gnl(int fd)
{
	char	*line;

	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		free(line);
	}
}

void	free_mlx_data(t_data *data)
{
	printf("ERROR: Map Anomoly detected, exiting program...\n");
	free_textures(data);
	free_map_grid(data);
	exit(EXIT_SUCCESS);
}

void	free_line_close_fd(char *line, int fd, t_data *data)
{
	printf("ERROR: Map Anomoly detected, exiting program...\n");
	free(line);
	free_gnl(fd);
	close(fd);
	free_textures(data);
	exit (EXIT_SUCCESS);
}

void	free_filepath_line_fd(char *path, char *line, int fd, t_data *data)
{
	printf("ERROR: Map Anomoly detected, exiting program...\n");
	free(path);
	free(line);
	free_gnl(fd);
	close(fd);
	free_textures(data);
	exit (EXIT_SUCCESS);
}
