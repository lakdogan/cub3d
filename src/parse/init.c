/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 22:23:55 by lakdogan          #+#    #+#             */
/*   Updated: 2025/12/05 21:18:06 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int    init_data(t_data *data, int argc, char **argv)
{
    data->gc = gc_create();
    char s;
    s = gc_malloc(data->gc, 21421);
    data->validation_case = VALIDATE_ARGC;
    data->argc = argc;
    if (validation(data) == ERROR)
        return (ERROR);
    data->map_path_string = argv[1];
    gc_free(data->gc, s);
    gc_collect(data->gc);
    return (INITIALIZATION_SUCCEED);
}
