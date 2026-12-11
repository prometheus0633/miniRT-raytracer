/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 21:14:37 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 12:42:20 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	hooksnshiit(t_data *data)
{
	mouse_hookes(data);
	key_hooks(data);
	mlx_hook(data->win_ptr, 17, 0, free_exit, data);
	mlx_loop(data->mlx);
}

int	main(int ac, char **av)
{
	t_data	data;

	ft_memset(&data, 0, sizeof(data));
	parsing(ac, av, &data);
	data.mlx = mlx_init();
	data.win_ptr = mlx_new_window(data.mlx, WIDTH, HEIGHT,
			"L USER MAKAYCODICH");
	init_xpm(&data);
	ray_trace(&data);
	hooksnshiit(&data);
	mlx_loop(data.mlx);
}
