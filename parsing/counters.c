/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   counters.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/02 00:00:00 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/02 17:52:14 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

static const char	*skip_ws(const char *s)
{
	while (s && *s && mywhitespace(*s))
		s++;
	return (s);
}

static int	is_token(const char *line, const char *tok)
{
	int			j;
	const char	*s;

	s = skip_ws(line);
	if (!s || !*s)
		return (0);
	j = 0;
	while (tok[j] && s[j] && s[j] == tok[j])
		j++;
	if (tok[j] != '\0')
		return (0);
	return (s[j] == '\0' || mywhitespace(s[j]));
}

int	light_counter(char **lines)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (lines[i])
	{
		if (is_token(lines[i], "L"))
			count++;
		i++;
	}
	return (count);
}

int	obj_counter(char **lines)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (lines[i])
	{
		count += is_token(lines[i], "sp");
		count += is_token(lines[i], "cy");
		count += is_token(lines[i], "pl");
		count += is_token(lines[i], "cn");
		i++;
	}
	return (count);
}
