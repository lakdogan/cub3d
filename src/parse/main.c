
#include "cub3d.h"

static void	load_test_map(t_data *data)
{
	static char	*grid[] = {
		"11111111",
		"10000001",
		"10001001",
		"10000101",
		"10101101",
		"10000001",
		"1W100001",
		"11111111",
		NULL
	};

	data->map.grid = grid;
	data->map.height = 8;
	data->map.width = 8;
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
