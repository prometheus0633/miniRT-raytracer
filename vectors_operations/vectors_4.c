/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vectors_4.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/03 11:14:44 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/01 22:28:43 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

t_vec3	project_vec_plan(t_vec3 v, t_vec3 n)
{
	return (sub_vec(v, scale_vec(n, dot_vec(v, n))));
}

t_color	new_clr(double r, double g, double b)
{
	return ((t_color){r, g, b});
}

t_color	add_clr(t_color v1, t_color v2)
{
	return ((t_color){v1.r + v2.r, v1.g + v2.g, v1.b + v2.b});
}

t_vec3	vector_reflect(t_vec3 v, t_vec3 n)
{
	t_vec3			result;
	const double	dot_product = 2 * (v.x * n.x + v.y * n.y + v.z * n.z);

	result.x = v.x - dot_product * n.x;
	result.y = v.y - dot_product * n.y;
	result.z = v.z - dot_product * n.z;
	return (result);
}
