/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 00:52:57 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 12:17:56 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	check_err_plane(t_objects *obj)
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

void	plane_pos_norm(char **line, t_data *data, int *index, int *i)
{
	int			j;
	t_objects	*pl;

	j = 0;
	pl = &data->parsed.obj[*index];
	pl->type = PLANE;
	pl->cord.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	pl->cord.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	pl->cord.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "bad plane infos !\n");
	(*i)++;
	j = 0;
	pl->vnormal.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	pl->vnormal.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	pl->vnormal.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "bad plane infos !\n");
	(*i)++;
}

void	plane_color(char **line, t_data *data, int *index, int *i)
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
	(*i)++;
}

static void	plane_optional(char **line, struct s_opt_ctx *ctx, int argc)
{
	if (argc == 4)
		set_mat_default(ctx->obj, ctx->data);
	else if (argc == 5)
		plane_opt_5(line, ctx);
	else if (argc == 6)
		plane_opt_6(line, ctx);
	else if (argc == 7)
		plane_opt_7(line, ctx);
}

void	parse_plane(char **line, t_data *data, int *index)
{
	int					i;
	int					argc;
	t_objects			*pl;
	struct s_opt_ctx	ctx;

	i = 1;
	pl = &data->parsed.obj[*index];
	argc = arr_size(line);
	if (argc < 4 || argc > 7)
		exitandfree(1, "bad plane infos !\n");
	plane_pos_norm(line, data, index, &i);
	plane_color(line, data, index, &i);
	ctx.data = data;
	ctx.index = index;
	ctx.i = &i;
	ctx.obj = pl;
	plane_optional(line, &ctx, argc);
	if (!check_err_plane(&(data->parsed.obj[*index])))
		exitandfree(1, "bad plane infos !\n");
	(*index)++;
}
