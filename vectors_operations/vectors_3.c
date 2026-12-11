/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vs_3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 11:01:55 by obouchou          #+#    #+#             */
/*   Updated: 2025/09/22 16:21:22 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

t_vec3	get_up_v(t_vec3 forward)
{
	t_vec3	up;
	float	d;

	up = new_vec(0, 1, 0);
	d = dot_vec(up, forward);
	if (d > 0.9)
		up = new_vec(0, 0, 1);
	else if (d < -0.9)
		up = new_vec(0, 0, -1);
	return (up);
}

double	length_vec_sqd(t_vec3 v1)
{
	return (v1.x * v1.x + v1.y * v1.y + v1.z * v1.z);
}

void	print_vec(t_vec3 v, const char *name)
{
	if (name)
		printf("%s = (%.6f, %.6f, %.6f)\n", name, v.x, v.y, v.z);
	else
		printf("(%.6f, %.6f, %.6f)\n", v.x, v.y, v.z);
}

t_vec3	vec_div(t_vec3 v, float value)
{
	t_vec3	new;

	new.x = v.x / value;
	new.y = v.y / value;
	new.z = v.z / value;
	return (new);
}

t_vec3	negative_vec(t_vec3 *v)
{
	v->x *= -1;
	v->y *= -1;
	v->z *= -1;
	return (*v);
}
