/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_parsing.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 00:00:00 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/02 18:00:34 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	is_xpm(char *str)
{
	int	len;

	if (!str)
		return (0);
	len = ft_strlen(str);
	if (len <= 4)
		return (0);
	return (!ft_strcmp(str + len - 4, ".xpm"));
}

void	get_texture(char *str, t_objects *obj)
{
	if (!is_xpm(str))
		return ;
	obj->img_path = ft_strdup(str, MALLOC_LASTING);
	obj->has_texture = 1;
}

void	get_bump_map(char *str, t_objects *obj)
{
	if (!is_xpm(str))
		return ;
	obj->bump_path = ft_strdup(str, MALLOC_LASTING);
	obj->has_bump = 1;
}
