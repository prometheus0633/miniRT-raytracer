/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ambiant.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 00:02:02 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/02 17:52:14 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	check_err_ambient(t_ambient *ambient)
{
	if (!isinrange(ambient->color.r, -1.0, 1.0))
		return (0);
	if (!isinrange(ambient->color.g, -1.0, 1.0))
		return (0);
	if (!isinrange(ambient->color.b, -1.0, 1.0))
		return (0);
	if (!isinrange(ambient->ratio, 0.0, 1.0))
		return (0);
	return (1);
}

void	parse_ambient(char **line, t_data *data)
{
	int	i;
	int	j;

	i = 1;
	j = 0;
	memset((void *)&data->parsed.ambiant, 0, sizeof(data->parsed.ambiant));
	if (arr_size(line) != 3)
		exitandfree(1, "bad ambient infos !\n");
	data->parsed.ambiant.ratio = parse_number(line[i], &j, data);
	if (line[i][j])
		exitandfree(1, "bad ambient infos !\n");
	i++;
	j = 0;
	data->parsed.ambiant.color.r = (parse_number(line[i], &j, data) / 255.f);
	skip_char(line[i], ',', &j);
	data->parsed.ambiant.color.g = (parse_number(line[i], &j, data) / 255.f);
	skip_char(line[i], ',', &j);
	data->parsed.ambiant.color.b = (parse_number(line[i], &j, data) / 255.f);
	if (line[i][j])
		exitandfree(1, "bad ambient infos !\n");
}
