/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_section.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbat <sbat@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/29 14:26:21 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/05 18:23:20 by sbat             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

static void	thread_render(t_thread_data *th)
{
	t_ray	local_ray;
	t_info	local_info;
	int		x;
	int		y;

	th->hit.ray = &local_ray;
	th->hit.info = &local_info;
	y = 0;
	while (y < th->e_y)
	{
		x = th->s_x;
		while (x < th->e_x)
		{
			th->data->id[x][y] = -1;
			local_ray = gen_ray(x, y, th->cam);
			th->clr = get_ray_clr(th->data, &th->hit, x, y);
			my_mlx_put_pixel(&th->data->img, x, y,
				color_create_rgb(th->clr));
			x++;
		}
		y++;
	}
}

void	*doraystuff(void *arg)
{
	thread_render((t_thread_data *)arg);
	return (NULL);
}

void	spawn_threads(t_data *data, pthread_t *t, t_thread_data *th)
{
	int	i;

	i = 0;
	while (i < data->num_threads)
	{
		th[i].s_x = i * WIDTH / data->num_threads;
		th[i].e_x = (i + 1) * WIDTH / data->num_threads;
		th[i].e_y = HEIGHT;
		th[i].cam = &data->parsed.cam;
		th[i].data = data;
		pthread_create(&t[i], NULL, doraystuff, &th[i]);
		i++;
	}
}

void	join_threads(t_data *data, pthread_t *t)
{
	int	i;

	i = 0;
	while (i < data->num_threads)
	{
		pthread_join(t[i], NULL);
		i++;
	}
}
