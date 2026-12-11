/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atos.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 22:51:26 by obouchou          #+#    #+#             */
/*   Updated: 2025/08/04 12:19:59 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

unsigned int	ft_atoi_u(const char *str)
{
	unsigned int	result;

	result = 0;
	while (mywhitespace(*str))
		str++;
	while (*str >= '0' && *str <= '9')
	{
		result = result * 10 + (*str - '0');
		str++;
	}
	if (*str && !mywhitespace(*str))
		exitandfree(1, "invalid info");
	return (result);
}

int	ft_atoi(const char *c)
{
	long	res;
	int		sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	while (c[i] == ' ' || (c[i] >= 9 && c[i] <= 13))
		i++;
	if (c[i] == '-' || c[i] == '+')
	{
		if (c[i] == '-')
			sign = -1;
		i++;
	}
	while (c[i] >= '0' && c[i] <= '9')
	{
		res = res * 10 + (c[i] - '0');
		if (res > INT_MAX || res < INT_MIN)
			exitandfree(1, "invalid info");
		i++;
	}
	return (res * sign);
}

t_color	ft_atocol(char *c)
{
	t_color	color;
	char	**str;

	str = ft_split(c, ',');
	if (!str[0] || !str[1] || !str[2] || str[3])
		exitandfree(1, "invalid object info\n");
	color.r = ft_atoi_u(str[0]);
	color.g = ft_atoi_u(str[1]);
	color.b = ft_atoi_u(str[2]);
	if (!isinrange(color.r, 0, 255) || !isinrange(color.g, 0, 255)
		|| !isinrange(color.b, 0, 255))
		exitandfree(1, "invalid info\n");
	return (color);
}

t_vec3	ft_atocor(char *c)
{
	t_vec3	cords;
	char	**str;

	str = ft_split(c, ',');
	if (!str[0] || !str[1] || !str[2] || str[3])
		exitandfree(1, "invalid object info\n");
	cords.x = ft_atof(str[0]);
	cords.y = ft_atof(str[1]);
	cords.z = ft_atof(str[2]);
	return (cords);
}

t_vec3	ft_atovec(char *c)
{
	t_vec3	vector;
	char	**str;

	str = ft_split(c, ',');
	if (!str[0] || !str[1] || !str[2] || str[3])
		exitandfree(1, "invalid object info\n");
	vector.x = ft_atof(str[0]);
	vector.y = ft_atof(str[1]);
	vector.z = ft_atof(str[2]);
	if (!isinrange(vector.x, -1, 1) || !isinrange(vector.y, -1, 1)
		|| !isinrange(vector.z, -1, 1))
		exitandfree(1, "invalid info\n");
	return (vector);
}
