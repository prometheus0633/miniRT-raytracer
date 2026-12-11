/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_camera.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 10:37:03 by obouchou          #+#    #+#             */
/*   Updated: 2025/12/22 18:13:47 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	init_camera(t_camera *cam)
{
	double	theta;
	double	half_height;

	if ((cam->vector.x == 0 && cam->vector.y == 1 && cam->vector.z == 0)
		|| (cam->vector.x == 0 && cam->vector.y == -1 && cam->vector.z == 0))
		cam->vector.z += 0.0001;
	cam->aspect_ratio = (double)WIDTH / (double)HEIGHT;
	theta = cam->fov * PI / 180.0;
	half_height = tan(theta / 2);
	cam->up_world = new_vec(0, 1, 0);
	cam->viewport_height = 2 * half_height;
	cam->viewport_width = cam->aspect_ratio * cam->viewport_height;
	cam->w = normalize(scale_vec(cam->vector, -1.0));
	cam->u = normalize(cross_product(cam->up_world, cam->w));
	cam->v = cross_product(cam->u, cam->w);
	cam->screen_u = scale_vec(cam->u, cam->viewport_width);
	cam->screen_v = scale_vec(cam->v, cam->viewport_height);
	cam->bottom_left = sub_vec(sub_vec(sub_vec(cam->cords,
					vec_div(negative_vec(&cam->screen_u), 2.0)),
				vec_div(cam->screen_v, 2.0)), cam->w);
}

t_ray	gen_ray(float x, float y, t_camera *cam)
{
	t_ray	ray;
	t_vec2	normal;

	normal.u = (float)x / (WIDTH - 1.0);
	normal.v = (float)y / (HEIGHT - 1.0);
	ray.pt1 = cam->cords;
	ray.pt2 = add_vec(cam->bottom_left, scale_vec(cam->screen_u, normal.u));
	ray.pt2 = add_vec(ray.pt2, scale_vec(cam->screen_v, normal.v));
	ray.direction = normalize(sub_vec(ray.pt2, ray.pt1));
	return (ray);
}
