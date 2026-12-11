/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_parsing.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 22:57:52 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/06 09:27:17 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

void	get_mat(char **line, t_data *data, int *index, int *i)
{
	int		j;
	double	checker;

	j = 0;
	data->parsed.obj[*index].m.ambient = data->parsed.ambiant.ratio;
	data->parsed.obj[*index].m.color = data->parsed.obj[*index].color;
	data->parsed.obj[*index].m.diffuse = (parse_number(line[*i], &j, data));
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].m.specular = (parse_number(line[*i], &j, data));
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].m.shininess = (parse_number(line[*i], &j, data));
	skip_char(line[*i], ',', &j);
	checker = (parse_number(line[*i], &j, data));
	if (!(checker == 0.0 || checker == 1.0))
		exitandfree(1, "bad checker flag (must be 0 or 1) !\n");
	data->parsed.obj[*index].m.checker = checker;
	skip_char(line[*i], ',', &j);
	data->parsed.obj[*index].m.m_obj = (parse_number(line[*i], &j, data));
	if (!isinrange(data->parsed.obj[*index].m.m_obj, 0.0, 1.0))
		exitandfree(1, "bad ratio !\n");
	if (line[*i][j])
		exitandfree(1, "bad material infos !\n");
	(*i)++;
}

void	set_mat_default(t_objects *obj, t_data *data)
{
	obj->m.ambient = data->parsed.ambiant.ratio;
	obj->m.color = obj->color;
	obj->m.diffuse = 0.9;
	obj->m.specular = 5;
	obj->m.shininess = 200.0;
	obj->m.checker = 0.0;
	obj->m.m_obj = 0.0;
}

int	arr_size(char **arr)
{
	int	i;

	i = 0;
	while (arr[i])
		i++;
	return (i);
}
