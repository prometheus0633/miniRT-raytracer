/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cone_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 17:35:40 by root              #+#    #+#             */
/*   Updated: 2026/01/03 13:04:18 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

t_quadratic	find_roots(t_quadratic q)
{
	q.root[0] = (-q.b - sqrtf(q.discr)) / (2 * q.a);
	q.root[1] = (-q.b + sqrtf(q.discr)) / (2 * q.a);
	return (q);
}

t_quadratic	init_cn_quadr(t_objects *cn, t_ray *ray, t_vec3 vorg)
{
	t_quadratic	q;
	double		k;

	k = tan(cn->angle_cone) * tan(cn->angle_cone);
	q.a = dot_vec(ray->direction, ray->direction) - (1 + k)
		* pow(dot_vec(ray->direction, cn->vnormal), 2);
	q.b = 2 * (dot_vec(ray->direction, vorg) - (1 + k) * dot_vec(ray->direction,
				cn->vnormal) * dot_vec(vorg, cn->vnormal));
	q.c = dot_vec(vorg, vorg) - (1 + k) * pow(dot_vec(vorg, cn->vnormal), 2);
	q.discr = (q.b * q.b) - (4 * q.a * q.c);
	return (q);
}

int	cone_prepare_hit(struct s_cone_ctx *c)
{
	t_vec3	v_org;

	v_org = sub_vec(c->ray->pt1, c->cone->cord);
	c->quad = init_cn_quadr(c->cone, c->ray, v_org);
	if (c->quad.discr < 0)
		return (0);
	c->quad = find_roots(c->quad);
	c->pt[0] = ray_at(*c->ray, c->quad.root[0]);
	c->h[0] = dot_vec(c->cone->vnormal, sub_vec(c->pt[0], c->cone->cord));
	c->pt[1] = ray_at(*c->ray, c->quad.root[1]);
	c->h[1] = dot_vec(c->cone->vnormal, sub_vec(c->pt[1], c->cone->cord));
	return (cond(c->h, c->quad.root, c->var, c->cone->h_cone));
}

static int	cone_root0_is_best(struct s_cone_ctx *c)
{
	if (!cc(c->h[0], c->quad.root[0], c->var, c->cone->h_cone))
		return (0);
	if (!cc(c->h[1], c->quad.root[1], c->var, c->cone->h_cone))
		return (1);
	return (c->quad.root[0] < c->quad.root[1]);
}

void	cone_commit_hit(struct s_cone_ctx *c)
{
	if (cone_root0_is_best(c))
		set_recor(c->info, c->quad.root[0], c->pt[0]);
	else
		set_recor(c->info, c->quad.root[1], c->pt[1]);
	update_cone_hit_record(*c->cone, c->ray, c->info);
}
