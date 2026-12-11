/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cone.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/12 16:37:37 by root              #+#    #+#             */
/*   Updated: 2026/01/03 09:44:22 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	check_err_cone(t_objects *obj)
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

void	cone_pos_axis(char **line, t_data *data, int *index, int *i)
{
	int			j;
	t_objects	*cn;

	j = 0;
	cn = &data->parsed.obj[*index];
	cn->type = CONE;
	cn->cord.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	cn->cord.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	cn->cord.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "parsing cone infos\n");
	(*i)++;
	j = 0;
	cn->vnormal.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	cn->vnormal.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	cn->vnormal.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "parsing cone infos\n");
	(*i)++;
}

void	cone_scale_color(char **line, t_data *data, int *index, int *i)
{
	int		j;

	j = 0;
	data->parsed.obj[*index].h_cone = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "parsing cone infos\n");
	(*i)++;
	j = 0;
	data->parsed.obj[*index].angle_cone = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "parsing cone infos\n");
	(*i)++;
	j = 0;
	data->parsed.obj[*index].color.r = parse_number(line[*i], &j, data);
	data->parsed.obj[*index].color.r /= 255.f;
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].color.g = (parse_number(line[*i], &j, data)
			/ 255.f);
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].color.b = (parse_number(line[*i], &j, data)
			/ 255.f);
	if (line[*i][j])
		exitandfree(1, "parsing cone infos\n");
	(*i)++;
}

static void	cone_optional(char **line, struct s_opt_ctx *ctx, int argc)
{
	if (argc == 7)
	{
		get_texture(line[*ctx->i], ctx->obj);
		if (!ctx->obj->has_texture)
			get_mat(line, ctx->data, ctx->index, ctx->i);
	}
	else if (argc == 8)
	{
		if (is_xpm(line[*ctx->i]) && is_xpm(line[*ctx->i + 1]))
		{
			get_texture(line[*ctx->i], ctx->obj);
			get_bump_map(line[*ctx->i + 1], ctx->obj);
		}
		else
		{
			get_mat(line, ctx->data, ctx->index, ctx->i);
			get_texture(line[*ctx->i], ctx->obj);
		}
	}
	else if (argc == 9)
	{
		get_mat(line, ctx->data, ctx->index, ctx->i);
		get_texture(line[*ctx->i], ctx->obj);
		get_bump_map(line[*ctx->i + 1], ctx->obj);
	}
}

void	parse_cone(char **line, t_data *data, int *index)
{
	int					i;
	int					argc;
	struct s_opt_ctx	ctx;

	i = 1;
	argc = arr_size(line);
	if (argc < 6 || argc > 9)
		exitandfree(1, "bad cone infos !\n");
	cone_pos_axis(line, data, index, &i);
	cone_scale_color(line, data, index, &i);
	ctx.data = data;
	ctx.index = index;
	ctx.i = &i;
	ctx.obj = &data->parsed.obj[*index];
	set_mat_default(ctx.obj, data);
	cone_optional(line, &ctx, argc);
	if (!check_err_cone(&(data->parsed.obj[*index])))
		exitandfree(1, "bad cone infos !\n");
	(*index)++;
}
