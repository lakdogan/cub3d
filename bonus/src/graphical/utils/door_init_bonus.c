/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_init_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:12:29 by lakdogan          #+#    #+#             */
/*   Updated: 2026/01/17 16:12:29 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../includes/cub3d_bonus.h"
#include "../../../includes/graphical_bonus.h"
#include <stdlib.h>

// clear_doors
static void	clear_doors(t_data *data, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		data->map.door_state[i] = DOOR_STATE_CLOSED;
		data->map.door_offset[i] = 0.0;
		i++;
	}
}

// init_doors
int	init_doors(t_data *data)
{
	int	size;

	size = data->map.width * data->map.height;
	if (size <= 0)
		return (INIT_FAILED);
	data->map.door_state = malloc(sizeof(char) * size);
	if (!data->map.door_state)
		return (INIT_FAILED);
	data->map.door_offset = malloc(sizeof(double) * size);
	if (!data->map.door_offset)
	{
		free(data->map.door_state);
		data->map.door_state = NULL;
		return (INIT_FAILED);
	}
	clear_doors(data, size);
	return (INIT_SUCCED);
}

// free_doors
void	free_doors(t_data *data)
{
	free(data->map.door_state);
	free(data->map.door_offset);
	data->map.door_state = NULL;
	data->map.door_offset = NULL;
}
