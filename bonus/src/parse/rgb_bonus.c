/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rgb_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:41:54 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 14:30:56 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

/**
 * When checking F or C
 * we make sure the prefix is correct
 * then we go through and pass any trailing spaces or tabs(remove?)
 * then we check if the first char is a number.
 * if its a number then basically we know this is probably RGB.
 */
int	switch_rgb_texture(char *line, char *prefix)
{
	char	*result;
	int		length;

	length = ft_strlen(prefix);
	if (strncmp(line, prefix, length) != 0)
		return (EXIT_SUCCESS);
	result = line + length;
	while (*result == ' ' || *result == '\t')
		result++;
	if (*result >= '0' && *result <= '9')
		return (EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

/**
 * Validates RGB value is within 0-255 range.
 */
int	validate_rgb_range(int r, int g, int b, int fd)
{
	if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255)
	{
		printf("ERROR: RGB values must be 0-255\n");
		close(fd);
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

static void	free_rgb_splits(char **rgb_str, char *line, int fd)
{	
	printf("ERROR: Invalid RGB format (use R,G,B)\n");
	if (rgb_str)
		ft_free_split(rgb_str);
	free(line);
	free_gnl_close_fd(fd);
	exit(EXIT_FAILURE);
}

static void	free_rgb(t_data *data, char **rgb_str, char *line, int fd)
{	
	printf("ERROR: Map Anomoly detected, exiting program...\n");
	free_textures(data);
	ft_free_split(rgb_str);
	free(line);
	free_gnl_close_fd(fd);
	exit(EXIT_FAILURE);
}

/**
 * Parses RGB string and converts to pixel color.
 * Returns packed RGBA color value.
 */
uint32_t	parse_rgb_value(char *line, char *prefix, int fd, t_data *data)
{
	char		**rgb_str;
	char		*line_being_read;
	int			rgb[3];
	uint32_t	color;

	line_being_read = ft_strtrim(line + ft_strlen(prefix), " \n\t");
	rgb_str = ft_split(line_being_read, ',');
	free(line_being_read);
	if (!rgb_str || !rgb_str[0] || !rgb_str[1] || !rgb_str[2])
		free_rgb_splits(rgb_str, line, fd);
	rgb[0] = ft_atoi(rgb_str[0]);
	rgb[1] = ft_atoi(rgb_str[1]);
	rgb[2] = ft_atoi(rgb_str[2]);
	if (validate_rgb_range(rgb[0], rgb[1], rgb[2], fd) == EXIT_FAILURE)
		free_rgb(data, rgb_str, line, fd);
	color = ft_pixel(rgb[0], rgb[1], rgb[2], 255);
	ft_free_split(rgb_str);
	return (color);
}
