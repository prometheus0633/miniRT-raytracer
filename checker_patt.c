/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_patt.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 01:03:15 by sbat              #+#    #+#             */
/*   Updated: 2026/01/04 00:50:48 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	checker_from_uv(float u, float v, float tiles)
{
	u = u - floor(u);
	v = v - floor(v);
	return ((((int)floor(u * tiles)) + ((int)floor(v * tiles))) % 2);
}

static int	checker_from_plane_world(float u, float v, float tile_size)
{
	return ((((int)floor(u / tile_size)) + ((int)floor(v / tile_size))) % 2);
}

static void	plane_checker_uv(t_hit *hit, t_objects *obj, float *u, float *v)
{
	t_vec3	u_axis;
	t_vec3	v_axis;

	get_uv_basis(obj->vnormal, &u_axis, &v_axis);
	*u = dot_vec(hit->info->point, u_axis);
	*v = dot_vec(hit->info->point, v_axis);
}

t_color	check_checker(t_data *data, t_hit *hit)
{
	int			pattern;
	float		u;
	float		v;
	t_objects	*obj;

	pattern = 0;
	u = 0.0f;
	v = 0.0f;
	obj = &data->parsed.obj[hit->info->index];
	if (obj->type == PLANE)
	{
		plane_checker_uv(hit, obj, &u, &v);
		pattern = checker_from_plane_world(u, v, 5.0f);
	}
	else if (obj->type == SPHERE || obj->type == CYLINDER || obj->type == CONE)
	{
		get_object_uv(hit, obj, &u, &v);
		pattern = checker_from_uv(u, v, 10.0f);
	}
	if (abs(pattern))
		return ((t_color){1.0, 1.0, 1.0});
	return ((t_color){0, 0, 0});
}
