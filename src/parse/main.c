/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/03 16:05:04 by dabierma          #+#    #+#             */
/*   Updated: 2025/12/09 17:13:05 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * @note simplified function call. remove main here before merging.
 */
int main(int argc, char *argv[])
{
	// t_data	data;
	
	handle_arguments(argc, argv);
	// mlx_start(&data);
	return (0);
}

/**
 * David:
 * @todo No player found on map @note Completed by accident?
 * @todo Too many players on map @note completed
 * @todo Map is empty
 * @todo Invalid map character, not 0 1 ' ' or NESW.
 * @todo Missing NO SO EA WE F C
 * @todo Duplicate NO SO EA WE F C
 * @todo Texture file doesnt exist.
 * @todo File is empty.
 * @todo Map is not enclosed
 * @todo Make sure texture is not added after the map. 
 * @todo Map is too early in file
 * @todo tabs + spaces in maps
 * @todo multiple blank lines in between map texture
 * @todo Map has no walkable tiles, and only spaces.
 * @todo Line says NO with nothing after, etc...
 * @todo do F and C correctly
 * @todo do RGB values correctly.
 * 
 */