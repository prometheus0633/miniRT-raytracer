/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shading.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 18:45:42 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 16:25:13 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	shadow_inter(t_objects obj, t_hit *hit, t_variation var, t_info *info)
{
	if (obj.type == SPHERE)
	{
		if (sphere_inter(&obj, hit->ray, var, info))
			return (1);
	}
	else if (obj.type == PLANE)
	{
		if (plane_inter(&obj, hit->ray, var, info))
			return (1);
	}
	else if (obj.type == CYLINDER)
	{
		if (cylinder_inter(&obj, hit->ray, var, info))
			return (1);
	}
	else if (obj.type == CONE)
	{
		if (cone_inter(&obj, hit->ray, var, info))
			return (1);
	}
	return (0);
}

int	hit_shadow(t_data *data, t_variation t, t_hit *hit, int ignored)
{
	int			i;
	t_info		info;
	t_variation	var;
	t_objects	*objs;

	objs = data->parsed.obj;
	i = 0;
	while (i < data->obj_count)
	{
		if (i != ignored && !objs[i].m.m_obj)
		{
			var.min = t.min;
			var.max = t.max;
			if (shadow_inter(objs[i], hit, var, &info))
				return (1);
		}
		i++;
	}
	return (0);
}

int	is_shadowed(t_vec3 hitpoint, t_data *data, int obj_index, t_vec3 light_pos)
{
	t_vec3		light_dir;
	t_ray		shadow_ray;
	t_info		tmp;
	t_variation	var;
	t_hit		hit;

	light_dir = sub_vec(light_pos, hitpoint);
	shadow_ray.pt1 = add_vec(hitpoint, scale_vec(normalize(light_dir), 1e-4));
	shadow_ray.direction = normalize(light_dir);
	var.min = 0.001;
	var.max = length_vec(light_dir);
	tmp.ignore_index = obj_index;
	hit.info = &tmp;
	hit.ray = &shadow_ray;
	hit.t = var;
	if (hit_shadow(data, var, &hit, obj_index))
		return (1);
	return (0);
}
