/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 15:16:48 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/02 18:01:36 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	find_hit_result(t_hit hit, double t_bt[2], t_vec3 pt_bt[2])
{
	int	hit_bt[2];

	hit_bt[0] = caps_hitted_helper(&hit, t_bt[0], pt_bt[0], 1);
	hit_bt[1] = caps_hitted_helper(&hit, t_bt[1], pt_bt[1], 0);
	if (hit_bt[0] && hit_bt[1])
	{
		if (t_bt[0] < t_bt[1])
			return (caps_hitted_helper(&hit, t_bt[0], pt_bt[0], 1));
		else
			return (caps_hitted_helper(&hit, t_bt[1], pt_bt[1], 0));
	}
	else if (hit_bt[0])
		return (caps_hitted_helper(&hit, t_bt[0], pt_bt[0], 1));
	else if (hit_bt[1])
		return (caps_hitted_helper(&hit, t_bt[1], pt_bt[1], 0));
	return (0);
}

double	calculate_t_bt(t_vec3 aot, t_ray ray, t_vec3 axis)
{
	if (fabs(dot_vec(ray.direction, axis)) < 1e-6)
		return (-1);
	return (dot_vec(aot, axis) / dot_vec(ray.direction, axis));
}

int	cap_hitted(t_objects cyl, t_ray *ray, t_variation var, t_info *info)
{
	t_hit	hit;
	double	t_bt[2];
	t_vec3	pt_bt[2];
	t_vec3	aot_bt[2];

	hit.obj = &cyl;
	hit.ray = ray;
	hit.t = var;
	hit.info = info;
	aot_bt[0] = sub_vec(cyl.btm_cap, ray->pt1);
	aot_bt[1] = sub_vec(cyl.top_cap, ray->pt1);
	t_bt[0] = calculate_t_bt(aot_bt[0], *ray, cyl.vnormal);
	t_bt[1] = calculate_t_bt(aot_bt[1], *ray, cyl.vnormal);
	pt_bt[0] = ray_at(*ray, t_bt[0]);
	pt_bt[1] = ray_at(*ray, t_bt[1]);
	return (find_hit_result(hit, t_bt, pt_bt));
}

int	hit_area(t_hit *hit, int hit_body)
{
	t_info	cap_info;
	int		cap_hit;

	cap_hit = cap_hitted(*hit->obj, hit->ray, hit->t, &cap_info);
	if (cap_hit && hit_body)
	{
		if (cap_info.t < hit->info->t)
			*hit->info = cap_info;
	}
	else if (cap_hit)
		*hit->info = cap_info;
	else if (!hit_body)
		return (0);
	return (1);
}

int	cylinder_inter(t_objects *cyl, t_ray *ray, t_variation var, t_info *info)
{
	t_hit		hit;
	t_vec3		btm_ray_vec;
	t_vec3		btm_ray_projected;
	t_vec3		ray_vec;
	t_quadratic	quadr;

	hit.t = var;
	init_hit(cyl, ray, info, &hit);
	btm_ray_vec = sub_vec(ray->pt1, cyl->btm_cap);
	btm_ray_projected = project_vec_plan(btm_ray_vec, cyl->vnormal);
	ray_vec = project_vec_plan(ray->direction, cyl->vnormal);
	quadr = init_quadratic(btm_ray_projected, ray_vec, cyl->scale.x / 2.0);
	if (quadr.discr < 0)
		return (0);
	quadr.root[0] = (-quadr.b - (sqrtf(quadr.discr))) / (quadr.a);
	quadr.root[1] = (-quadr.b + (sqrtf(quadr.discr))) / (quadr.a);
	if (!hit_area(&hit, hit_checker(quadr.root, &hit, 0, 0)))
		return (0);
	upd_hit_info(info, info->point, cyl->btm_cap, cyl->vnormal);
	if_inside(info, ray, &info->normal);
	if (!hit_area(&hit, hit_checker(quadr.root, &hit, 0, 0)))
		return (0);
	return (1);
}
