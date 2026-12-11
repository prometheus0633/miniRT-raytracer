/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/23 17:14:57 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/06 10:28:52 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

static void	zero_diffuse_and_specular(t_color *diffuse, t_color *specular)
{
	*diffuse = new_clr(0, 0, 0);
	*specular = new_clr(0, 0, 0);
}

t_color	lighting(t_material m, t_light light, t_hit *hit, int in_shadow)
{
	t_light_helper	lh;
	t_color			diffuse;
	t_color			specular;

	lh.eff_color = dot_vec_clr(scale_clr(m.color, light.ratio), light.color);
	lh.light_vec = normalize(sub_vec(light.cords, hit->info->point));
	lh.lg_d_norm = fmax(0, dot_vec(lh.light_vec, hit->info->normal));
	diffuse = scale_clr(lh.eff_color, m.diffuse * lh.lg_d_norm);
	lh.ref_vec = vector_reflect(negative_vec(&lh.light_vec), hit->info->normal);
	specular = scale_clr(light.color,
			light.ratio * m.specular * pow(dot_vec(lh.ref_vec,
					hit->ray->direction), m.shininess));
	if (!(dot_vec(lh.ref_vec, hit->ray->direction) > 0))
		specular = new_clr(0, 0, 0);
	if (!(lh.lg_d_norm >= 0 && !in_shadow))
		zero_diffuse_and_specular(&diffuse, &specular);
	return (add_clr(diffuse, specular));
}

void	light_obj(t_color *total, t_data *data, t_hit *hit, int in_shadow)
{
	int			i;
	t_light		obj;
	t_material	mat;

	mat = get_material(data, hit->info->index);
	i = 0;
	while (i < data->obj_count)
	{
		if (data->parsed.obj[i].m.m_obj)
		{
			if (mat.m_obj > 0.0)
				break ;
			obj.color = data->parsed.obj[i].color;
			obj.cords = data->parsed.obj[i].cord;
			obj.ratio = data->parsed.obj[i].m.m_obj;
			in_shadow = is_shadowed(hit->info->point, data, hit->info->index,
					obj.cords);
			*total = add_clr(*total, lighting(mat, obj, hit, in_shadow));
		}
		i++;
	}
}
