/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_types.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 22:04:45 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/02 17:59:50 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

#define WS_SPLIT "\t\n\v\f\r    "

bool	isinrange(float n, float min, float max)
{
	return (n >= min && n <= max);
}

void	parse_line(t_data *data, int *obj_index, int *light_index)
{
	if (!ft_strcmp(data->single_line[0], "C"))
		parse_camera(data->single_line, data);
	else if (!ft_strcmp(data->single_line[0], "A"))
		parse_ambient(data->single_line, data);
	else if (!ft_strcmp(data->single_line[0], "L"))
		parse_light(data->single_line, data, light_index);
	else if (!ft_strcmp(data->single_line[0], "sp"))
		parse_sphere(data->single_line, data, obj_index);
	else if (!ft_strcmp(data->single_line[0], "pl"))
		parse_plane(data->single_line, data, obj_index);
	else if (!ft_strcmp(data->single_line[0], "cy"))
		parse_cylinder(data->single_line, data, obj_index);
	else if (!ft_strcmp(data->single_line[0], "cn"))
		parse_cone(data->single_line, data, obj_index);
	else
		exitandfree(1, "bad file !\n");
}

void	get_content(t_data *data)
{
	int	i;
	int	obj_idx;
	int	light_idx;

	i = 0;
	obj_idx = 0;
	light_idx = 0;
	if (!check_if_valid(data->lines, 'C', 1, 1) || !check_if_valid(data->lines,
			'L', 1, 100) || !check_if_valid(data->lines, 'A', 0, 1))
		exitandfree(1, "bad file data");
	data->obj_count = obj_counter(data->lines);
	data->parsed.light_count = light_counter(data->lines);
	data->parsed.obj = ft_calloc((data->obj_count + 1), sizeof(t_objects));
	if (data->parsed.light_count > 0)
		data->parsed.light = ft_calloc(data->parsed.light_count,
				sizeof(t_light));
	else
		data->parsed.light = NULL;
	while (data->lines[i])
	{
		data->single_line = ft_split_two(data->lines[i], WS_SPLIT);
		if (data->single_line && data->single_line[0])
			parse_line(data, &obj_idx, &light_idx);
		i++;
	}
}
