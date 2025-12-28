#include "cub3d.h"
#include "graphical.h"

// returns absolute value for int
static int	ft_abs(int n)
{
	if (n < 0)
		return (-n);
	return (n);
}

// draws a pixel if inside the image
static void	put_pixel_safe(t_line *l)
{
	if (l->x0 < 0 || l->y0 < 0 || l->x0 >= (int)l->img->width
		|| l->y0 >= (int)l->img->height)
		return ;
	mlx_put_pixel(l->img, l->x0, l->y0, l->col);
}

// initializes line drawing state
static void	line_init(t_line *l)
{
	l->dx = ft_abs(l->x1 - l->x0);
	l->dy = ft_abs(l->y1 - l->y0);
	l->sx = -1;
	l->sy = -1;
	if (l->x0 < l->x1)
		l->sx = 1;
	if (l->y0 < l->y1)
		l->sy = 1;
	l->err = l->dx - l->dy;
}

// steps one iteration in bresenham
static void	line_step(t_line *l)
{
	l->e2 = 2 * l->err;
	if (l->e2 > -l->dy)
	{
		l->err -= l->dy;
		l->x0 += l->sx;
	}
	if (l->e2 < l->dx)
	{
		l->err += l->dx;
		l->y0 += l->sy;
	}
}

// draws a line using bresenham algorithm
void	draw_line_bresenham(t_line *l)
{
	line_init(l);
	while (1)
	{
		put_pixel_safe(l);
		if (l->x0 == l->x1 && l->y0 == l->y1)
			break ;
		line_step(l);
	}
}
