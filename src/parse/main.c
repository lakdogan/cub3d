
#include "cub3d.h"

// static void	load_test_map(t_data *data)
// {
// 	static char	*grid[] = {
// 		"1111111111111111",
// 		"1E00000000000001",
// 		"1011111111111101",
// 		"1000000000010001",
// 		"1111111110111101",
// 		"1000000010010001",
// 		"1011111011110101",
// 		"1010001000010101",
// 		"1010111111010101",
// 		"1010100001010101",
// 		"1010101111010101",
// 		"1010101000010101",
// 		"1010111111110101",
// 		"1000000000000001",
// 		"1011111111111101",
// 		"1111111111111111",
// 		NULL
// 	};

// 	data->map.grid = grid;
// 	data->map.height = 16;
// 	data->map.width = 16;
// }

int	main(int argc, char **argv)
{
	t_data	data;

	// (void)argc;
	// (void)argv;
	// load_test_map(&data);
	handle_arguments(argc, argv, &data);
	if (mlx_start(&data) == ERROR)
		return (1);
	return (0);
}

/**
 * David:
 * @todo No player found on map @note Completed by accident?
 * @todo Too many players on map @note completed
 * @todo Map is empty
 * @todo Invalid map character, not 0 1 ' ' or NESW.
 * @todo Missing NO SO EA WE F C
 * @todo Duplicate NO SO EA WE F C
 * @todo Texture file doesnt exist.
 * @todo File is empty.
 * @todo Map is not enclosed
 * @todo Make sure texture is not added after the map. 
 * @todo Map is too early in file
 * @todo tabs + spaces in maps
 * @todo multiple blank lines in between map texture
 * @todo Map has no walkable tiles, and only spaces.
 * @todo Line says NO with nothing after, etc...
 * @todo do F and C correctly
 * @todo do RGB values correctly.
 * 
 */