/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cone.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 17:29:54 by root              #+#    #+#             */
/*   Updated: 2026/01/03 12:58:02 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

void	set_recor(t_info *info, double root, t_vec3 pt)
{
	info->t = root;
	info->point = pt;
}

int	cc(double height, double root, t_variation var, double cn_h)
{
	return (height >= 0 && height <= cn_h && root >= var.min
		&& root <= var.max);
}

int	cond(double height[], double root[], t_variation var, double h)
{
	return (cc(height[0], root[0], var, h) || cc(height[1], root[1], var, h));
}

void	update_cone_hit_record(t_objects cone, t_ray *ray, t_info *info)
{
	t_vec3	point_on_axis;

	point_on_axis = add_vec(cone.cord, scale_vec(cone.vnormal,
				dot_vec(sub_vec(info->point, cone.cord), cone.vnormal)));
	info->normal = normalize(sub_vec(info->point, point_on_axis));
	if_inside(info, ray, &info->normal);
}

int	cone_inter(t_objects *cone, t_ray *ray, t_variation var, t_info *info)
{
	struct s_cone_ctx	c;

	c.cone = cone;
	c.ray = ray;
	c.var = var;
	c.info = info;
	if (!cone_prepare_hit(&c))
		return (0);
	cone_commit_hit(&c);
	return (1);
}
