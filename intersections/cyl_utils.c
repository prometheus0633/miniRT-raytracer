/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cyl_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 15:58:48 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/02 17:52:14 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	inter_validation(double h, double root, t_hit *hit)
{
	return (h >= 0 && h <= hit->obj->scale.z && root >= hit->t.min
		&& root <= hit->t.max);
}

void	set_hit_info(t_hit *hit, double root, t_vec3 point)
{
	hit->info->t = root;
	hit->info->point = point;
}

t_quadratic	init_quadratic(t_vec3 btm_ray_prj, t_vec3 ray_vec, float radius)
{
	t_quadratic	quadr;

	quadr.a = dot_vec(ray_vec, ray_vec);
	quadr.b = dot_vec(btm_ray_prj, ray_vec);
	quadr.c = (dot_vec(btm_ray_prj, btm_ray_prj) - radius * radius);
	quadr.discr = quadr.b * quadr.b - (quadr.a * quadr.c);
	return (quadr);
}

void	init_hit(t_objects *cyl, t_ray *ray, t_info *info, t_hit *hit)
{
	hit->obj = cyl;
	hit->ray = ray;
	hit->info = info;
}

void	upd_hit_info(t_info *info, t_vec3 point, t_vec3 cap_bottom, t_vec3 axis)
{
	info->normal = normalize(sub_vec(point, add_vec(cap_bottom, scale_vec(axis,
						dot_vec(sub_vec(point, cap_bottom), axis)))));
}
