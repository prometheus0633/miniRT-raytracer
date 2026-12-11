/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_uv.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 01:07:44 by sbat              #+#    #+#             */
/*   Updated: 2026/01/04 00:50:32 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	get_uv_basis(t_vec3 normal, t_vec3 *u_axis, t_vec3 *v_axis)
{
	t_vec3	ref;

	ref = new_vec(0, 1, 0);
	if (fabs(normal.y) > 0.9)
		ref = new_vec(0, 0, 1);
	*u_axis = normalize(cross_product(ref, normal));
	*v_axis = cross_product(normal, *u_axis);
}

void	get_sphere_uv(t_hit *hit, t_objects *obj, float *u, float *v)
{
	t_vec3	l_point;

	l_point = normalize(sub_vec(hit->info->point, obj->cord));
	*u = (atan2(l_point.z, l_point.x)) / (2 * PI) + 0.5;
	*v = acos(l_point.y) / PI;
}

void	get_plane_uv(t_hit *hit, t_objects *obj, float *u, float *v)
{
	t_vec3	u_axis;
	t_vec3	v_axis;

	get_uv_basis(obj->vnormal, &u_axis, &v_axis);
	*u = dot_vec(hit->info->point, u_axis);
	*v = dot_vec(hit->info->point, v_axis);
	*u = *u - floor(*u);
	*v = *v - floor(*v);
}

void	get_cylinder_uv(t_hit *hit, t_objects *obj, float *u, float *v)
{
	t_vec3	local;
	t_vec3	u_axis;
	t_vec3	v_axis;
	float	theta;
	float	height;

	if (fabs(dot_vec(hit->info->normal, obj->vnormal)) > 0.9)
	{
		get_plane_uv(hit, obj, u, v);
		return ;
	}
	get_uv_basis(obj->vnormal, &u_axis, &v_axis);
	local = sub_vec(hit->info->point, obj->cord);
	theta = atan2(dot_vec(local, v_axis), dot_vec(local, u_axis));
	*u = (theta + PI) / (2.0 * PI);
	height = dot_vec(local, obj->vnormal);
	*v = (height + (obj->scale.z / 2.0f)) / obj->scale.z;
}

void	get_cone_uv(t_hit *hit, t_objects *obj, float *u, float *v)
{
	t_vec3	local;
	t_vec3	u_axis;
	t_vec3	v_axis;
	float	theta;
	float	height;

	if (fabs(dot_vec(hit->info->normal, obj->vnormal)) > 0.95)
	{
		get_plane_uv(hit, obj, u, v);
		return ;
	}
	get_uv_basis(obj->vnormal, &u_axis, &v_axis);
	local = sub_vec(hit->info->point, obj->cord);
	theta = atan2(dot_vec(local, v_axis), dot_vec(local, u_axis));
	*u = (theta + PI) / (2.0 * PI);
	height = dot_vec(local, obj->vnormal);
	*v = height / obj->h_cone;
}
