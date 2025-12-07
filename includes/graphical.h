#ifndef GRAPHICAL_H
# define GRAPHICAL_H

# include "MLX42/MLX42.h"
# include "garbage_collector.h"
# include <cub3d.h>
# include <stdbool.h>

typedef struct s_img
{
	mlx_image_t	*img;
	int			width;
	int			height;
}				t_img;

typedef struct s_mlx
{
	mlx_t		*mlx;
	int			win_width;
	int			win_height;
	t_img		frame;
}				t_mlx;

int32_t			mlx_start(void);

#endif
