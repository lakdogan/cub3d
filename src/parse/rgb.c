/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rgb.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:41:54 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/08 17:46:20 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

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
