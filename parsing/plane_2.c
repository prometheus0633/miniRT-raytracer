/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 12:18:09 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 12:18:20 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

void	plane_opt_5(char **line, struct s_opt_ctx *ctx)
{
	get_texture(line[*ctx->i], ctx->obj);
	if (!ctx->obj->has_texture)
		get_mat(line, ctx->data, ctx->index, ctx->i);
}

void	plane_opt_6(char **line, struct s_opt_ctx *ctx)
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

void	plane_opt_7(char **line, struct s_opt_ctx *ctx)
{
	get_mat(line, ctx->data, ctx->index, ctx->i);
	get_texture(line[*ctx->i], ctx->obj);
	get_bump_map(line[*ctx->i + 1], ctx->obj);
}
