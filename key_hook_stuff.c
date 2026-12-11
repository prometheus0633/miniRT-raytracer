/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   key_hook_stuff.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 11:08:47 by sbat              #+#    #+#             */
/*   Updated: 2026/01/04 01:00:08 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	move(t_data *data, t_vec3 *pos, t_camera cam)
{
	int	changed;

	changed = 0;
	changed += move_vertical(data, pos, cam);
	changed += move_horizontal(data, pos, cam);
	return (changed);
}

int	rotate_cam(t_data *data, t_vec3 *vector, t_vec3 *saved, float *angle)
{
	int	changed;

	changed = 0;
	if (data->key.arrowr)
	{
		*angle -= 0.03;
		if (*angle >= 2 * PI)
			*angle -= 2 * PI;
		vector->x = saved->x * cos(*angle) - saved->z * sin(*angle);
		vector->z = saved->x * sin(*angle) + saved->z * cos(*angle);
		changed = 1;
	}
	if (data->key.arrowl)
	{
		*angle += 0.03;
		if (*angle < 0)
			*angle += 2 * PI;
		vector->x = saved->x * cos(*angle) - saved->z * sin(*angle);
		vector->z = saved->x * sin(*angle) + saved->z * cos(*angle);
		changed = 1;
	}
	return (changed);
}

int	move_object(t_data *data)
{
	int	changed;
	int	d;

	d = data->key.lasttouched;
	changed = 0;
	changed = move(data, &data->parsed.obj[d].cord, data->parsed.cam);
	if (data->parsed.obj[d].type == CYLINDER)
	{
		move(data, &data->parsed.obj[d].btm_cap,
			data->parsed.cam);
		move(data, &data->parsed.obj[d].top_cap,
			data->parsed.cam);
	}
	return (changed);
}

int	toggles(t_data *data)
{
	int	d;
	int	changed;

	d = data->key.lasttouched;
	if (d == -1)
		return (0);
	changed = 0;
	if (d == -2)
	{
		changed = move(data, &data->parsed.cam.cords, data->parsed.cam);
		changed += rotate_cam(data, &data->parsed.cam.vector,
				&data->parsed.cam.save_vector, &data->parsed.cam.angle);
	}
	else if (d == -3)
		changed = move(data, &data->parsed.light->cords, data->parsed.cam);
	else
		changed = move_object(data);
	if (changed)
		ray_trace(data);
	return (0);
}

void	key_hooks(t_data *data)
{
	mlx_loop_hook(data->mlx, toggles, data);
	mlx_hook(data->win_ptr, ON_KEYDOWN, 1L << 0, keydown, data);
	mlx_hook(data->win_ptr, ON_KEYUP, 1L << 1, keyup, data);
}
