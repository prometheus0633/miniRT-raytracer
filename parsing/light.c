/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   light.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 00:16:23 by obouchou          #+#    #+#             */
/*   Updated: 2025/08/04 13:45:37 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	check_err_light(t_light *light)
{
	if (!isinrange(light->ratio, 0.0, 1.0))
		return (0);
	if (!isinrange(light->color.r, 0.0, 1.0))
		return (0);
	if (!isinrange(light->color.g, 0.0, 1.0))
		return (0);
	if (!isinrange(light->color.b, 0.0, 1.0))
		return (0);
	return (1);
}

void	light_position(char **line, t_data *data, int *i, int idx)
{
	int	j;

	j = 0;
	data->parsed.light[idx].cords.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.light[idx].cords.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.light[idx].cords.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "bad light infos!\n");
	(*i)++;
}

void	light_ratio_color(char **line, t_data *data, int *i, int idx)
{
	int	j;

	j = 0;
	data->parsed.light[idx].ratio = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "bad light infos!\n");
	(*i)++;
	j = 0;
	data->parsed.light[idx].color.r = (parse_number(line[*i], &j, data)
			/ 255.f);
	skip_char(line[*i], ',', &j);
	data->parsed.light[idx].color.g = (parse_number(line[*i], &j, data)
			/ 255.f);
	skip_char(line[*i], ',', &j);
	data->parsed.light[idx].color.b = (parse_number(line[*i], &j, data)
			/ 255.f);
	if (line[*i][j])
		exitandfree(1, "bad light infos !\n");
}

void	parse_light(char **line, t_data *data, int *index)
{
	int	i;
	int	idx;

	i = 1;
	idx = *index;
	if (arr_size(line) != 4)
		exitandfree(1, "bad light infos !\n");
	light_position(line, data, &i, idx);
	light_ratio_color(line, data, &i, idx);
	if (!check_err_light(&(data->parsed.light[idx])))
		exitandfree(1, "bad light infos !\n");
	(*index)++;
}
