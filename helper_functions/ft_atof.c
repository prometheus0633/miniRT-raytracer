/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atof.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 22:02:52 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/02 17:45:50 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

static const char	*skip_ws(const char *s)
{
	while (*s == ' ' || (*s >= 9 && *s <= 13))
		s++;
	return (s);
}

static float	parse_uinteger(const char **s)
{
	float	result;

	result = 0.0f;
	while (**s >= '0' && **s <= '9')
	{
		result = (result * 10.0f) + (**s - '0');
		(*s)++;
	}
	return (result);
}

static float	parse_fraction(const char **s)
{
	float	fraction;
	float	divisor;

	if (**s != '.')
		return (0.0f);
	(*s)++;
	fraction = 0.0f;
	divisor = 1.0f;
	while (**s >= '0' && **s <= '9')
	{
		fraction = (fraction * 10.0f) + (**s - '0');
		divisor *= 10.0f;
		(*s)++;
	}
	return (fraction / divisor);
}

float	ft_atof(const char *str)
{
	float	sign;
	float	result;

	str = skip_ws(str);
	sign = 1.0f;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
			sign = -1.0f;
		str++;
	}
	result = parse_uinteger(&str);
	result += parse_fraction(&str);
	return (result * sign);
}
