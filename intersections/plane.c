/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 15:04:58 by obouchou          #+#    #+#             */
/*   Updated: 2025/09/29 15:11:19 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	plane_inter(t_objects *plane, t_ray *ray, t_variation var, t_info *info)
{
	double	v_dist;
	double	v_org;
	double	tmp;

	v_dist = dot_vec(plane->vnormal, ray->direction);
	if (fabs(v_dist) < 1e-8)
		return (0);
	v_org = dot_vec(plane->vnormal, plane->cord) - dot_vec(plane->vnormal,
			ray->pt1);
	tmp = v_org / v_dist;
	if (tmp < var.min || tmp > var.max)
		return (0);
	info->t = tmp;
	info->point = ray_at(*ray, info->t);
	info->normal = plane->vnormal;
	if (dot_vec(plane->vnormal, ray->direction) > 0)
		negative_vec(&info->normal);
	return (1);
}
