/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_valid.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 00:00:00 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/02 17:52:14 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	check_if_valid(char **lines, char c, int min, int max)
{
	int	i;
	int	j;
	int	count;

	i = 0;
	count = 0;
	while (lines[i])
	{
		j = 0;
		while (lines[i][j] && mywhitespace(lines[i][j]))
			j++;
		if (lines[i][j] == c)
			count++;
		i++;
	}
	return (isinrange(count, min, max));
}
