/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 21:20:31 by lakdogan          #+#    #+#             */
/*   Updated: 2025/12/04 23:18:29 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/**
 * prints validation errors
 */
void	validation_errors(t_data *data)
{
	if (data->error == INVALID_ARGUMENT_COUNT)
		ft_printf("ERROR: to less or many arguments\n%s", USAGE);
	if (data->error == INVALID_PATH)
		ft_printf("ERROR: This path is invalid\n%s", USAGE);
	if (data->error == INVALID_MAP)
		ft_printf("ERROR: Map is invalid/broken\n%s", USAGE);
}

/**
 * top level error msg dispatcher
 * calls function and maybe functions in future
 * to print error msg depending on
 * the integer value of
 * data.error
 */
void	send_error_msg(t_data *data)
{
	validation_errors(data);
}