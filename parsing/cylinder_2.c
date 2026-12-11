/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 12:00:49 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 12:31:23 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

void	cylinder_opt_7(char **line, struct s_opt_ctx *ctx)
{
	get_texture(line[*ctx->i], ctx->obj);
	if (!ctx->obj->has_texture)
		get_mat(line, ctx->data, ctx->index, ctx->i);
}

void	cylinder_opt_8(char **line, struct s_opt_ctx *ctx)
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

void	cylinder_opt_9(char **line, struct s_opt_ctx *ctx)
{
	get_mat(line, ctx->data, ctx->index, ctx->i);
	get_texture(line[*ctx->i], ctx->obj);
	get_bump_map(line[*ctx->i + 1], ctx->obj);
}

void	cylinder_optional(char **line, struct s_opt_ctx *ctx, int argc)
{
	if (argc == 7)
		cylinder_opt_7(line, ctx);
	else if (argc == 8)
		cylinder_opt_8(line, ctx);
	else if (argc == 9)
		cylinder_opt_9(line, ctx);
}
