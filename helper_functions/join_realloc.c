/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   join_realloc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 21:53:09 by obouchou          #+#    #+#             */
/*   Updated: 2025/08/03 21:54:03 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

size_t	ft_strlen(const char *s)
{
	size_t	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

char	*ft_strdup(char *c, int fn)
{
	char	*ret;
	int		i;

	if (!c)
		return (NULL);
	i = 0;
	ret = my_malloc(sizeof(char) * (ft_strlen(c) + 1), fn);
	while (c[i])
	{
		ret[i] = c[i];
		i++;
	}
	ret[i] = '\0';
	return (ret);
}

size_t	ft_strlcat(char *dst, const char *src, size_t size)
{
	size_t	i;
	size_t	j;
	size_t	dl;
	size_t	sl;

	if (!src)
		return (size);
	sl = ft_strlen(src);
	if (!dst)
		return (sl);
	dl = ft_strlen(dst);
	j = 0;
	i = dl;
	if (i >= size)
		return (sl + size);
	while (src[j] && i < size - 1)
	{
		dst[i] = src[j];
		j++;
		i++;
	}
	dst[i] = '\0';
	return (dl + sl);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;
	size_t	slen;

	if (!src)
		return (0);
	slen = ft_strlen(src);
	i = 0;
	if (dstsize == 0 || !dst)
		return (slen);
	while (i + 1 < dstsize && src[i])
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (slen);
}

char	*join_realloc(char *s1, char *s2, int fn)
{
	int		l1;
	int		l2;
	char	*ret;

	if (!s1)
		return (ft_strdup(s2, fn));
	l1 = ft_strlen(s1);
	l2 = ft_strlen(s2);
	ret = my_malloc(sizeof(char) * (l1 + l2 + 1), fn);
	ft_strlcpy(ret, s1, l1 + 1);
	ft_strlcat(ret, s2, l1 + l2 + 1);
	return (ret);
}
