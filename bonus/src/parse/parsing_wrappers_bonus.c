/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_wrappers_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dabierma <dabierma@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/08 16:41:38 by dabierma          #+#    #+#             */
/*   Updated: 2026/01/08 16:41:39 by dabierma         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

/**
 * Save some lines just in case open fails at any point.
 */

int	open_file_wrapper(char *filepath)
{
	int	fd;

	fd = open(filepath, O_RDONLY);
	if (fd < 0)
	{
		printf("ERROR: File not found, %s\n", filepath);
		exit (EXIT_FAILURE);
	}
	return (fd);
}

int	filepath_wrapper(char *filepath)
{
	if (filepath == NULL)
	{
		printf("ERROR: No map was selected\n");
		exit (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	extension_wrapper(char *filepath)
{
	if (!check_cub_extension(filepath))
	{
		printf("ERROR: file not found or missing .cub extension.\n");
		exit (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

/**
 * Wrapper function to safely check that the argument count.
 */
int	check_argc(int argc)
{
	if (argc != 2)
	{
		printf("%s", "ERROR: Invalid argument count. \n");
		exit (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

/**
 * Wrapper function to safely open .cub file
 */
int	check_argv(char *filepath)
{
	int	fd;

	filepath_wrapper(filepath);
	extension_wrapper(filepath);
	fd = open_file_wrapper(filepath);
	close(fd);
	return (EXIT_SUCCESS);
}
