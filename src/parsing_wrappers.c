#include "cub3d.h"

/**
 * Save some lines just in case open fails at any point.
 */

int open_file_wrapper(char *filepath)
{
    int fd;

    fd = open(filepath, O_RDONLY);
	if (fd < 0)
	{
		printf("ERROR: File not found, %s\n", filepath);
		exit (EXIT_FAILURE);
	}
    	printf("SUCCESS: File opened, %s\n", filepath);
    return (fd);
}

int filepath_wrapper(char *filepath)
{
	if (filepath == NULL)
	{
		printf("ERROR: No map was selected\n");
		exit (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int extension_wrapper(char *filepath)
{
    if (!check_cub_extension(filepath))
    {
        printf("ERROR: file not found or missing .cub extension.\n");
        exit (EXIT_FAILURE);
    }
	return (EXIT_SUCCESS);
}

int protect_line(char *line, int fd)
{
    if (!line)
    {
        close(fd);
        printf("ERROR: Mapfile is empty.\n");
        exit (EXIT_FAILURE);
    }
    return (EXIT_SUCCESS);
}
