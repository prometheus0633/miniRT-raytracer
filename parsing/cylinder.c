/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbat <sbat@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 00:52:45 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/05 18:59:22 by sbat             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	check_err_cylinder(t_objects *obj)
{
	if (!isinrange(obj->color.r, 0.0, 1.0))
		return (0);
	if (!isinrange(obj->color.g, 0.0, 1.0))
		return (0);
	if (!isinrange(obj->color.b, 0.0, 1.0))
		return (0);
	if (!isinrange(obj->vnormal.x, -1, 1))
		return (0);
	if (!isinrange(obj->vnormal.y, -1, 1))
		return (0);
	if (!isinrange(obj->vnormal.z, -1, 1))
		return (0);
	return (1);
}

void	cylinder_pos_norm(char **line, t_data *data, int *index, int *i)
{
	int			j;
	t_objects	*cyl;

	j = 0;
	cyl = &data->parsed.obj[*index];
	cyl->type = CYLINDER;
	cyl->cord.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	cyl->cord.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	cyl->cord.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "parsing cylinder infos\n");
	(*i)++;
	j = 0;
	cyl->vnormal.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	cyl->vnormal.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	cyl->vnormal.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "parsing cylinder infos\n");
	(*i)++;
}

void	cylinder_scale_color(char **line, t_data *data, int *index, int *i)
{
	int			j;
	t_objects	*cyl;

	cyl = &data->parsed.obj[*index];
	j = 0;
	cyl->scale.x = parse_number(line[*i], &j, data);
	cyl->radius = cyl->scale.x / 2.0f;
	if (line[*i][j])
		exitandfree(1, "parsing cylinder infos\n");
	j = 0;
	cyl->scale.y = parse_number(line[*i], &j, data);
	(*i)++;
	j = 0;
	cyl->scale.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "parsing cylinder infos\n");
	(*i)++;
}

static void	cylinder_color(char **line, t_data *data, int *index, int *i)
{
	int		j;

	j = 0;
	data->parsed.obj[*index].color.r = (parse_number(line[*i], &j, data)
			/ 255.f);
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].color.g = (parse_number(line[*i], &j, data)
			/ 255.f);
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].color.b = (parse_number(line[*i], &j, data)
			/ 255.f);
	if (line[*i][j])
		exitandfree(1, "parsing cylinder infos\n");
	(*i)++;
}

void	parse_cylinder(char **line, t_data *data, int *index)
{
	int					i;
	int					argc;
	t_objects			*cyl;
	struct s_opt_ctx	ctx;

	i = 1;
	argc = arr_size(line);
	if (argc < 6 || argc > 9)
		exitandfree(1, "bad cylinder infos !\n");
	cyl = &data->parsed.obj[*index];
	cylinder_pos_norm(line, data, index, &i);
	cylinder_scale_color(line, data, index, &i);
	cylinder_color(line, data, index, &i);
	cyl->top_cap = add_vec(cyl->cord, scale_vec(cyl->vnormal, cyl->scale.z
				/ 2.0));
	cyl->btm_cap = add_vec(cyl->cord, scale_vec(cyl->vnormal, -cyl->scale.z
				/ 2.0));
	ctx.data = data;
	ctx.index = index;
	ctx.i = &i;
	ctx.obj = cyl;
	(set_mat_default(cyl, data), cylinder_optional(line, &ctx, argc));
	if (!check_err_cylinder(&(data->parsed.obj[*index])))
		exitandfree(1, "bad cylinder infos !\n");
	(*index)++;
}
