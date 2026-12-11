/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   r_trace2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:34:56 by obouchou          #+#    #+#             */
/*   Updated: 2025/12/29 14:53:53 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	set_record(double *closest, t_info *tr, t_info *info, int index)
{
	*closest = tr->t;
	*info = *tr;
	info->index = index;
	return (1);
}

t_material	get_material(t_data *data, int index)
{
	t_material	mat;

	mat = (t_material){0};
	if (index < 0 || index >= data->obj_count)
		return (mat);
	if (data->parsed.obj[index].type == SPHERE)
		mat = data->parsed.obj[index].m;
	else if (data->parsed.obj[index].type == PLANE)
		mat = data->parsed.obj[index].m;
	else if (data->parsed.obj[index].type == CYLINDER)
		mat = data->parsed.obj[index].m;
	else if (data->parsed.obj[index].type == CONE)
		mat = data->parsed.obj[index].m;
	return (mat);
}

void	clamp_color(t_color *c)
{
	if (c->r > 1.0f)
		c->r = 1.0f;
	if (c->g > 1.0f)
		c->g = 1.0f;
	if (c->b > 1.0f)
		c->b = 1.0f;
}
