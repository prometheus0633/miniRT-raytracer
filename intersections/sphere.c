/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 10:33:28 by obouchou          #+#    #+#             */
/*   Updated: 2025/09/29 17:20:44 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

t_vec3	ray_at(t_ray ray, float t)
{
	return (add_vec(ray.pt1, scale_vec(ray.direction, t)));
}

t_vec3	get_normal(t_info *info, t_objects *sphere)
{
	return (vec_div(sub_vec(info->point, sphere->cord), sphere->radius));
}

void	if_inside(t_info *info, t_ray *ray, t_vec3 *out_normal)
{
	info->front_face = dot_vec(ray->direction, *out_normal) < 0;
	if (info->front_face)
		info->normal = *out_normal;
	else
		info->normal = negative_vec(out_normal);
}

static int	check_root_val(t_variation t, t_vec3 delta, double sqrt_disc,
		double *root)
{
	if (t.min > *root || *root > t.max)
	{
		*root = (-delta.y + sqrt_disc) / delta.x;
		if (t.min > *root || *root > t.max)
			return (0);
	}
	return (1);
}

int	sphere_inter(t_objects *sphere, t_ray *ray, t_variation var, t_info *info)
{
	t_vec3	dist;
	t_vec3	delta;
	t_vec3	fixed_nrml;
	double	disc;
	double	root;

	dist = sub_vec(ray->pt1, sphere->cord);
	delta.x = length_vec_sqd(ray->direction);
	delta.y = dot_vec(dist, ray->direction);
	delta.z = length_vec_sqd(dist) - sphere->radius * sphere->radius;
	disc = delta.y * delta.y - (delta.x * delta.z);
	if (disc < 0)
		return (0);
	root = (-delta.y - sqrt(disc)) / delta.x;
	if (!check_root_val(var, delta, sqrt(disc), &root))
		return (0);
	info->t = root;
	info->point = ray_at(*ray, info->t);
	fixed_nrml = get_normal(info, sphere);
	if_inside(info, ray, &fixed_nrml);
	return (1);
}
