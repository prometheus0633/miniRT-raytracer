/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 00:53:35 by sbat              #+#    #+#             */
/*   Updated: 2026/01/04 00:47:15 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	move_vertical(t_data *data, t_vec3 *pos, t_camera cam)
{
	int	changed;

	changed = 0;
	(void)cam;
	if (data->key.arrowu)
	{
		pos->y += 0.1;
		changed = 1;
	}
	if (data->key.arrowd)
	{
		pos->y -= 0.1;
		changed = 1;
	}
	return (changed);
}

int	strafe(t_data *data, t_vec3 *pos, t_camera cam)
{
	int		changed;
	t_vec3	right;

	if (data->key.a_key)
	{
		right = normalize(cross_product(cam.vector, cam.up_world));
		pos->x += right.x * 0.1;
		pos->y += right.y * 0.1;
		pos->z += right.z * 0.1;
		changed = 1;
	}
	if (data->key.d_key)
	{
		right = normalize(cross_product(cam.vector, cam.up_world));
		pos->x -= right.x * 0.1;
		pos->y -= right.y * 0.1;
		pos->z -= right.z * 0.1;
		changed = 1;
	}
	return (changed);
}

int	move_horizontal(t_data *data, t_vec3 *pos, t_camera cam)
{
	int		changed;

	changed = 0;
	if (data->key.w_key)
	{
		pos->x += cam.vector.x * 0.1;
		pos->y += cam.vector.y * 0.1;
		pos->z += cam.vector.z * 0.1;
		changed = 1;
	}
	if (data->key.s_key)
	{
		pos->x -= cam.vector.x * 0.1;
		pos->y -= cam.vector.y * 0.1;
		pos->z -= cam.vector.z * 0.1;
		changed = 1;
	}
	changed += strafe(data, pos, cam);
	return (changed);
}
