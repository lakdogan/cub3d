/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:41:25 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/14 13:16:15 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	main(int argc, char **argv)
{
	t_data	data;

	handle_arguments(argc, argv, &data);
	if (mlx_start(&data) == ERROR)
		return (1);
	free_textures(&data);
	free_map_grid(&data);
	return (0);
}

/**
 * David:
 * @todo No player found on map @note Completed by accident?
 * @todo Too many players on map @note completed
 * @todo Map is empty @note completed
 * @todo Invalid map character, not 0 1 ' ' or NESW. @note completed
 * @todo Missing NO SO EA WE F C
 * @todo Duplicate NO SO EA WE F C
 * @todo Texture file doesnt exist. @note completed
 * @todo File is empty. @note completed
 * @todo Map is not enclosed @note completed
 * @todo Make sure texture is not added after the map. @note completed
 * @todo Map is too early in file @note completed
 * @todo tabs + spaces in maps @ note completed
 * @todo multiple blank lines in between map texture @note completed
 * @todo Map has no walkable tiles, and only spaces. @note completed
 * @todo Line says NO with nothing after, etc... @note completed
 * @todo do F and C correctly
 * @todo do RGB values correctly.
 */