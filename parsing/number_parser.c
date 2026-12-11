/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   number_parser.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 23:22:20 by obouchou          #+#    #+#             */
/*   Updated: 2025/10/21 10:39:40 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

void	skip_char(char *line, char c, int *index)
{
	if (line[*index] != c || !line[*index])
		exitandfree(1, "Error\n check configuration file\n");
	(*index)++;
	if (!line[*index])
		exitandfree(1, "Error\n check configuration file\n");
}

float	get_fractional_part(char *str, int *index, int sign)
{
	float	res;
	int		i;
	float	j;

	i = *index;
	res = 0.0;
	if (str[i] == '.')
	{
		i++;
		j = 0.1;
		while (ft_isdigit(str[i]))
		{
			res = res + sign * j * (str[i] - '0');
			j /= 10;
			i++;
		}
	}
	*index = i;
	return (res);
}

float	bring_number(char *str, int *index, int sign)
{
	float	res;
	int		i;

	i = *index;
	res = 0.0;
	if (!ft_isdigit(str[i]))
		exitandfree(1, "EROOR in number's parsing \n");
	while (ft_isdigit(str[i]))
	{
		res = 10 * res + sign * (str[i] - '0');
		i++;
	}
	res += get_fractional_part(str, &i, sign);
	*index = i;
	return (res);
}

float	parse_number(char *str, int *index, t_data *data)
{
	int		i;
	float	res;
	int		sign;

	i = *index;
	res = 0.0;
	sign = 1;
	(void)data;
	while (str[i] && mywhitespace(str[i]))
		i++;
	if (strrchr("+-", str[i]))
	{
		if (str[i] == '-')
			sign = -1;
		skip_char(str, str[i], &i);
	}
	res = bring_number(str, &i, sign);
	while (str[i] && mywhitespace(str[i]))
		i++;
	*index = i;
	return (res);
}
