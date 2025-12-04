/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: lakdogan <lakdogan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 21:02:23 by lakdogan          #+#    #+#             */
/*   Updated: 2025/12/04 23:16:37 by lakdogan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int validate_argc(t_data *data)
{
    if (data->argc != VALID)
    {
        data->error = INVALID_ARGUMENT_COUNT;
        return (ERROR);
    }
    return (VALID);
}

int validate_map(t_data *data)
{
	int fd;
	char *line;

	fd = open(data->map_path_string, O_RDONLY);
	if (fd < 0)
		return (ERROR);
	line = get_next_line(fd);
    if (!line)
    {
        close(fd);
        return (ERROR);
    }
	while (line)
	{
		if (ft_strncmp(line, "NO ", 3) == 0)
			data->textures.north = ft_strtrim(line + 3, " \n");
        //else the other textures basically. 
		free(line);
		line = get_next_line(fd);
        //maybe i need to include a helper function here or separate call
        //in main to validate the map is correctly made with all walls.
    }
	close(fd);
    return(VALID);
}

int	validation(t_data *data)
{
	if (data->validation_case == VALIDATE_ARGC && validate_argc(data) == ERROR)
		return (send_error_msg(data), ERROR);
    else if (data->validation_case == VALIDATE_ARGC)
    {
        data->validation_case += NEXT;
        return (CASE_VALIDATION_PASSED);
    }
    return(CASE_VALIDATION_PASSED);
}