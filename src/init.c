/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 22:23:55 by lakdogan          #+#    #+#             */
/*   Updated: 2025/12/04 22:48:45 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int    init_data(t_data *data, int argc, char **argv)
{
    data->validation_case = VALIDATE_ARGC;
    data->argc = argc;
    if (validation(data) == ERROR)
        return (ERROR);
    data->map_path_string = argv[1];
    return (INITIALIZATION_SUCCEED);
}
