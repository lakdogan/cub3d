
#include "cub3d.h"

static void	load_test_map(t_data *data)
{
	static char	*grid[] = {
		"1111111111111111",
		"1E00000000000001",
		"1011111111111101",
		"1000000000010001",
		"1111111110111101",
		"1000000010010001",
		"1011111011110101",
		"1010001000010101",
		"1010111111010101",
		"1010100001010101",
		"1010101111010101",
		"1010101000010101",
		"1010111111110101",
		"1000000000000001",
		"1011111111111101",
		"1111111111111111",
		NULL
	};

	data->map.grid = grid;
	data->map.height = 16;
	data->map.width = 16;
}

int	main(int argc, char **argv)
{
	t_data	data;

	(void)argc;
	(void)argv;
	load_test_map(&data);
	if (mlx_start(&data) == ERROR)
		return (1);
	return (0);
}
