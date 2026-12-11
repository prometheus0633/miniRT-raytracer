/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_colors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 18:43:14 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/01 22:12:18 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_img	new_mlx_image(void *mlx_ptr)
{
	t_img	image;

	image.img = mlx_new_image(mlx_ptr, WIDTH, HEIGHT);
	image.addr = mlx_get_data_addr(image.img, &image.bpp, &image.line_length,
			&image.endian);
	return (image);
}

unsigned int	color_create_rgb(t_color color)
{
	int	r;
	int	g;
	int	b;

	r = (int)(255.999 * color.r);
	g = (int)(255.999 * color.g);
	b = (int)(255.999 * color.b);
	return (((r & 0xff) << 16) | ((g & 0xff) << 8) | (b & 0xff));
}

void	my_mlx_put_pixel(t_img *img, int x, int y, unsigned int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_length + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}
