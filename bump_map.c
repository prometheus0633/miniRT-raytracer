/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bump_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 00:55:31 by sbat              #+#    #+#             */
/*   Updated: 2026/01/03 12:10:21 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

float	get_bump_height(t_img *bump, float u, float v)
{
	t_color	c;

	c = get_pixel_color(bump, u, v);
	return (c.r);
}

void	get_slope(float h, float h_u, float h_v, t_hit *hit)
{
	t_vec3	tangent;
	t_vec3	bitangent;
	t_vec3	new_normal;

	get_uv_basis(hit->info->normal, &tangent, &bitangent);
	new_normal = add_vec(hit->info->normal, scale_vec(tangent,
				(h - h_u) * 1.0f));
	new_normal = add_vec(new_normal, scale_vec(bitangent, (h - h_v) * 1.0f));
	hit->info->normal = normalize(new_normal);
}

void	apply_bump_map(t_data *data, t_hit *hit)
{
	t_objects	*obj;
	float		u;
	float		v;

	obj = &data->parsed.obj[hit->info->index];
	u = 0;
	v = 0;
	get_object_uv(hit, obj, &u, &v);
	get_slope(get_bump_height(&obj->bump_map, u, v),
		get_bump_height(&obj->bump_map, u + obj->step_x, v),
		get_bump_height(&obj->bump_map, u, v + obj->step_y), hit);
}
