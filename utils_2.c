/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 22:12:59 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/01 22:36:37 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*v;
	unsigned char	k;

	if (!s)
		return (NULL);
	k = (unsigned char)c;
	v = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		v[i] = k;
		i++;
	}
	return (s);
}
