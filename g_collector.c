/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   g_collector.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbat <sbat@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 21:36:33 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/01 01:03:50 by sbat             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	free_lst(t_truck **allocated)
{
	t_truck	*tmp;

	if (!*allocated)
		return ;
	tmp = *allocated;
	while (tmp)
	{
		free(tmp->ptr);
		tmp = tmp->next;
		free(*allocated);
		*allocated = tmp;
	}
}

static void	mallocfail(t_truck **allocatedtmp, t_truck **allocatedlasting)
{
	write(2, "malloc failed!\n", 15);
	free_lst(allocatedtmp);
	free_lst(allocatedlasting);
	exit(1);
}

void	*my_malloc(size_t size, int fn)
{
	static t_truck	*allocatedtmp = NULL;
	static t_truck	*allocatedlasting = NULL;
	t_truck			*new;

	if (fn == FREE_TMP)
		return (free_lst(&allocatedtmp), NULL);
	if (fn == FREE_LASTING)
		return (free_lst(&allocatedlasting), NULL);
	new = malloc(sizeof(t_truck));
	if (!new)
		mallocfail(&allocatedtmp, &allocatedlasting);
	new->ptr = malloc(size);
	if (!new->ptr)
		(free(new), mallocfail(&allocatedtmp, &allocatedlasting));
	if (fn == MALLOC_TMP)
	{
		new->next = allocatedtmp;
		allocatedtmp = new;
	}
	if (fn == MALLOC_LASTING)
	{
		new->next = allocatedlasting;
		allocatedlasting = new;
	}
	return (new->ptr);
}
