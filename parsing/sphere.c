/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 00:37:52 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 12:04:19 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	check_err_sphere(t_objects *obj)
{
	if (!isinrange(obj->color.r, 0.0, 1.0))
		return (0);
	if (!isinrange(obj->color.g, 0.0, 1.0))
		return (0);
	if (!isinrange(obj->color.b, 0.0, 1.0))
		return (0);
	return (1);
}

void	sphere_position(char **line, t_data *data, int *index, int *i)
{
	int		j;

	j = 0;
	data->parsed.obj[*index].type = SPHERE;
	data->parsed.obj[*index].cord.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].cord.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].cord.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "bad sphere infos !\n");
	(*i)++;
}

static void	sphere_optional(char **line, struct s_opt_ctx *ctx, int argc)
{
	if (argc == 5)
	{
		get_texture(line[*ctx->i], ctx->obj);
		if (ctx->obj->has_texture == 0)
			get_mat(line, ctx->data, ctx->index, ctx->i);
	}
	else if (argc == 6)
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
	else if (argc == 7)
	{
		get_mat(line, ctx->data, ctx->index, ctx->i);
		get_texture(line[*ctx->i], ctx->obj);
		get_bump_map(line[*ctx->i + 1], ctx->obj);
	}
}

void	sphere_color_radius(char **line, t_data *data, int *index, int *i)
{
	int		j;

	j = 0;
	data->parsed.obj[*index].radius = (parse_number(line[*i], &j, data) / 2.0f);
	if (line[*i][j])
		exitandfree(1, "bad sphere infos !\n");
	(*i)++;
	j = 0;
	data->parsed.obj[*index].color.r = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].color.g = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].color.b = parse_number(line[*i], &j, data);
	data->parsed.obj[*index].color.r /= 255.f;
	data->parsed.obj[*index].color.g /= 255.f;
	data->parsed.obj[*index].color.b /= 255.f;
	if (line[*i][j])
		exitandfree(1, "bad sphere infos !\n");
	(*i)++;
}

void	parse_sphere(char **line, t_data *data, int *index)
{
	int					i;
	int					argc;
	struct s_opt_ctx	ctx;

	i = 1;
	argc = arr_size(line);
	if (argc < 4 || argc > 7)
		exitandfree(1, "bad sphere infos !\n");
	sphere_position(line, data, index, &i);
	sphere_color_radius(line, data, index, &i);
	ctx.data = data;
	ctx.index = index;
	ctx.i = &i;
	ctx.obj = &data->parsed.obj[*index];
	set_mat_default(ctx.obj, data);
	sphere_optional(line, &ctx, argc);
	if (!check_err_sphere(&(data->parsed.obj[*index])))
		exitandfree(1, "bad sphere infos !\n");
	(*index)++;
}
