/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray_trace.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbat <sbat@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/21 11:30:07 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/05 19:11:14 by sbat             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	try_intersect(t_objects *obj, t_ray *ray, t_variation var,
		t_info *i)
{
	if (obj->type == SPHERE)
		return (sphere_inter(obj, ray, var, i));
	if (obj->type == PLANE)
		return (plane_inter(obj, ray, var, i));
	if (obj->type == CYLINDER)
		return (cylinder_inter(obj, ray, var, i));
	if (obj->type == CONE)
		return (cone_inter(obj, ray, var, i));
	return (0);
}

int	check_hits(t_data *data, t_hit *hit)
{
	int			i;
	t_variation	var;
	t_info		info;

	i = 0;
	while (i < data->obj_count)
	{
		var.min = hit->t.min;
		var.max = hit->t.max;
		if (try_intersect(&data->parsed.obj[i], hit->ray, var, &info))
		{
			hit->t.max = info.t;
			*hit->info = info;
			hit->info->index = i;
		}
		i++;
	}
	return (hit->info->t > 0);
}

static t_color	shade_hit(t_data *data, t_hit *hit, t_material mat)
{
	t_color	total;
	int		i;
	int		in_shadow;

	if (data->parsed.obj[hit->info->index].has_bump)
		apply_bump_map(data, hit);
	total = dot_vec_clr(mat.color, data->parsed.ambiant.color);
	total = scale_clr(total, data->parsed.ambiant.ratio);
	negative_vec(&hit->ray->direction);
	i = 0;
	while (i < data->parsed.light_count)
	{
		if (mat.m_obj > 0.0)
			break ;
		in_shadow = is_shadowed(hit->info->point, data, hit->info->index,
				data->light[i].cords);
		total = add_clr(total, lighting(mat, data->light[i], hit, in_shadow));
		i++;
	}
	light_obj(&total, data, hit, in_shadow);
	if (mat.m_obj > 0.0)
		total = scale_clr(total, mat.m_obj * 20);
	negative_vec(&hit->ray->direction);
	clamp_color(&total);
	return (total);
}

t_color	get_ray_clr(t_data *data, t_hit *hit, float x, float y)
{
	t_material	mat;
	t_objects	*obj;

	hit->t.min = 0.001;
	hit->t.max = HUGE_VAL;
	hit->info->t = -1;
	hit->info->index = -1;
	if (!check_hits(data, hit))
		return ((t_color){0, 0, 0});
	if (x >= 0 && y >= 0)
		data->id[(int)x][(int)y] = hit->info->index;
	obj = &data->parsed.obj[hit->info->index];
	mat = get_material(data, hit->info->index);
	if (obj->has_texture)
		mat.color = get_texture_color(data, hit);
	else if (obj->m.checker == 1.0)
		mat.color = check_checker(data, hit);
	return (shade_hit(data, hit, mat));
}

void	ray_trace(t_data *data)
{
	pthread_t		*threads;
	t_thread_data	*th_data;

	data->img = new_mlx_image(data->mlx);
	init_camera(&data->parsed.cam);
	threads = malloc(sizeof(pthread_t) * data->num_threads);
	th_data = malloc(sizeof(t_thread_data) * data->num_threads);
	spawn_threads(data, threads, th_data);
	join_threads(data, threads);
	free(threads);
	free(th_data);
	mlx_put_image_to_window(data->mlx, data->win_ptr, data->img.img, 0, 0);
	mlx_destroy_image(data->mlx, data->img.img);
	data->img.img = NULL;
}
