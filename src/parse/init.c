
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
