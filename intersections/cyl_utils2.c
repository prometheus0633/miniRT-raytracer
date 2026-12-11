/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cyl_utils2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/04 11:09:49 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 13:12:57 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

static void	upd_points(double root[2], t_hit *hit, t_vec3 p[2], double h[2])
{
	p[0] = ray_at(*hit->ray, root[0]);
	h[0] = dot_vec(hit->obj->vnormal, sub_vec(p[0], hit->obj->btm_cap));
	p[1] = ray_at(*hit->ray, root[1]);
	h[1] = dot_vec(hit->obj->vnormal, sub_vec(p[1], hit->obj->btm_cap));
}

int	hit_checker(double root[2], t_hit *hit, int vinter1, int vinter2)
{
	t_vec3	p[2];
	double	h[2];

	upd_points(root, hit, p, h);
	vinter1 = inter_validation(h[0], root[0], hit);
	vinter2 = inter_validation(h[1], root[1], hit);
	if (vinter1 && vinter2)
	{
		if (root[0] < root[1])
			set_hit_info(hit, root[0], p[0]);
		else
			set_hit_info(hit, root[1], p[1]);
		return (1);
	}
	else if (vinter1 || vinter2)
	{
		if (vinter1)
			set_hit_info(hit, root[0], p[0]);
		else
			set_hit_info(hit, root[1], p[1]);
		return (1);
	}
	return (0);
}

int	caps_hitted_helper(t_hit *hit, double t_val, t_vec3 pt, int is_btm)
{
	const double	eps = 1e-6;
	t_vec3			cap;
	double			radius;

	cap = hit->obj->top_cap;
	if (is_btm)
		cap = hit->obj->btm_cap;
	radius = length_vec(sub_vec(pt, cap));
	if (t_val < hit->t.min || t_val > hit->t.max)
		return (0);
	if (radius > hit->obj->radius - eps)
		return (0);
	hit->info->t = t_val;
	hit->info->point = pt;
	hit->info->normal = hit->obj->vnormal;
	if (is_btm)
		hit->info->normal = scale_vec(hit->info->normal, -1);
	if_inside(hit->info, hit->ray, &hit->info->normal);
	return (1);
}
