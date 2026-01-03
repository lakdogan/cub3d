
#include "cub3d.h"

static char	g_row0[] = "1111111111111111";
static char	g_row1[] = "1E02220000000001";
static char	g_row2[] = "1011111111111101";
static char	g_row3[] = "1000000000010001";
static char	g_row4[] = "1111111110111101";
static char	g_row5[] = "1000000010010001";
static char	g_row6[] = "1011111011110101";
static char	g_row7[] = "1010001000010101";
static char	g_row8[] = "1010111111010101";
static char	g_row9[] = "1010100001010101";
static char	g_row10[] = "1010101111010101";
static char	g_row11[] = "1010101000010101";
static char	g_row12[] = "1010111111110101";
static char	g_row13[] = "1000000000000001";
static char	g_row14[] = "1011111111111101";
static char	g_row15[] = "1111111111111111";

static char	*g_grid[] = {
	g_row0,
	g_row1,
	g_row2,
	g_row3,
	g_row4,
	g_row5,
	g_row6,
	g_row7,
	g_row8,
	g_row9,
	g_row10,
	g_row11,
	g_row12,
	g_row13,
	g_row14,
	g_row15,
	NULL
};

static void	load_test_map(t_data *data)
{
	data->map.grid = g_grid;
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
