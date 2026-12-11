/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vectors_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 13:50:57 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/01 22:27:29 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

t_color	scale_clr(t_color v1, double s)
{
	return ((t_color){v1.r * s, v1.g * s, v1.b * s});
}

t_vec3	add_vec(t_vec3 v1, t_vec3 v2)
{
	return ((t_vec3){v1.x + v2.x, v1.y + v2.y, v1.z + v2.z});
}

t_vec3	sub_vec(t_vec3 v1, t_vec3 v2)
{
	return ((t_vec3){v1.x - v2.x, v1.y - v2.y, v1.z - v2.z});
}

t_vec3	scale_vec(t_vec3 v1, double s)
{
	return ((t_vec3){v1.x * s, v1.y * s, v1.z * s});
}

t_vec3	new_vec(double x, double y, double z)
{
	return ((t_vec3){x, y, z});
}
