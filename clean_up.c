/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_up.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 12:41:09 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 12:42:28 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	exitandfree(int exit_status, char *c)
{
	if (c)
		write(2, c, ft_strlen(c));
	my_malloc(0, FREE_TMP);
	my_malloc(0, FREE_LASTING);
	exit(exit_status);
}

static void	cleanup_textures(t_data *data)
{
	int	i;

	if (!data || !data->mlx || !data->parsed.obj)
		return ;
	i = 0;
	while (i < data->obj_count)
	{
		if (data->parsed.obj[i].has_texture
			&& data->parsed.obj[i].texture.img)
			mlx_destroy_image(data->mlx, data->parsed.obj[i].texture.img);
		if (data->parsed.obj[i].has_bump
			&& data->parsed.obj[i].bump_map.img)
			mlx_destroy_image(data->mlx, data->parsed.obj[i].bump_map.img);
		i++;
	}
}

void	cleanup_and_exit(t_data *data, int exit_status, char *c)
{
	if (data && data->mlx)
	{
		cleanup_textures(data);
		if (data->img.img)
			mlx_destroy_image(data->mlx, data->img.img);
		data->img.img = NULL;
		if (data->win_ptr)
			mlx_destroy_window(data->mlx, data->win_ptr);
		data->win_ptr = NULL;
		mlx_destroy_display(data->mlx);
		free(data->mlx);
		data->mlx = NULL;
	}
	exitandfree(exit_status, c);
}

int	free_exit(t_data *data)
{
	cleanup_and_exit(data, 0, "DONE\n");
	return (0);
}
