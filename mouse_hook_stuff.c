/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_hook_stuff.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/25 11:08:51 by sbat              #+#    #+#             */
/*   Updated: 2026/01/01 22:36:23 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	mousekeyup(int key, int x, int y, t_data *data)
{
	(void)x;
	(void)y;
	if (key == ML)
	{
		if (data->key.lasttouched < 0)
			return (0);
		data->key.mousel = 0;
		ray_trace(data);
	}
	return (0);
}

int	mousekeydown(int key, int x, int y, t_data *data)
{
	if (key == ML)
	{
		data->key.lasttouched = data->id[x][y];
		if (data->id[x][y] < 0)
			return (0);
		data->key.mousel = 1;
		data->key.x = x;
		data->key.y = y;
	}
	return (0);
}

void	mouse_hookes(t_data *data)
{
	mlx_hook(data->win_ptr, ON_MOUSEDOWN, (1L << 2), mousekeydown, data);
	mlx_hook(data->win_ptr, ON_MOUSEUP, (1L << 3), mousekeyup, data);
}
