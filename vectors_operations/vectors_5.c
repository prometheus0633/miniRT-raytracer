/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vectors_5.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 22:28:08 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/01 22:31:40 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

t_color	dot_vec_clr(t_color a, t_color b)
{
	return ((t_color){a.r * b.r, a.g * b.g, a.b * b.b});
}

t_vec3	add_vec_clr(t_vec3 v1, t_color v2)
{
	return ((t_vec3){v1.x + v2.r, v1.y + v2.g, v1.z + v2.b});
}
