/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 00:53:47 by sbat              #+#    #+#             */
/*   Updated: 2026/01/03 12:20:55 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	get_object_uv(t_hit *hit, t_objects *obj, float *u, float *v)
{
	if (obj->type == SPHERE)
		get_sphere_uv(hit, obj, u, v);
	else if (obj->type == PLANE)
		get_plane_uv(hit, obj, u, v);
	else if (obj->type == CYLINDER)
		get_cylinder_uv(hit, obj, u, v);
	else if (obj->type == CONE)
		get_cone_uv(hit, obj, u, v);
}

t_color	get_pixel_color(t_img *tex, float u, float v)
{
	int				x;
	int				y;
	int				offset;
	unsigned int	color;
	t_color			rgb;

	u = u - floor(u);
	v = v - floor(v);
	x = (int)(u * (tex->width - 1));
	y = (int)((1.0 - v) * (tex->height - 1));
	offset = (y * tex->line_length) + (x * (tex->bpp / 8));
	color = *(unsigned int *)(tex->addr + offset);
	rgb.r = ((color >> 16) & 0xFF) / 255.0f;
	rgb.g = ((color >> 8) & 0xFF) / 255.0f;
	rgb.b = (color & 0xFF) / 255.0f;
	return (rgb);
}

t_color	get_texture_color(t_data *data, t_hit *hit)
{
	t_objects	*obj;
	float		u;
	float		v;

	obj = &data->parsed.obj[hit->info->index];
	u = 0;
	v = 0;
	get_object_uv(hit, obj, &u, &v);
	return (get_pixel_color(&obj->texture, u, v));
}
