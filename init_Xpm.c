/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_Xpm.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/03 12:21:05 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 12:22:32 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	init_bump_map(t_data *data, t_objects *obj)
{
	if (obj->has_bump && obj->bump_path)
	{
		obj->bump_map.img = mlx_xpm_file_to_image(data->mlx,
				obj->bump_path, &obj->bump_map.width, &obj->bump_map.height);
		if (!obj->bump_map.img)
			cleanup_and_exit(data, 1, "Error: Texture file\n");
		obj->bump_map.addr = mlx_get_data_addr(obj->bump_map.img,
				&obj->bump_map.bpp, &obj->bump_map.line_length,
				&obj->bump_map.endian);
		obj->step_x = 1.0f / (float)obj->bump_map.width;
		obj->step_y = 1.0f / (float)obj->bump_map.height;
	}
}

static void	init_textures(t_data *data, t_objects *obj)
{
	if (obj->has_texture && obj->img_path)
	{
		obj->texture.img = mlx_xpm_file_to_image(data->mlx,
				obj->img_path, &obj->texture.width, &obj->texture.height);
		if (!obj->texture.img)
			cleanup_and_exit(data, 1, "Error: Texture file\n");
		obj->texture.addr = mlx_get_data_addr(obj->texture.img,
				&obj->texture.bpp, &obj->texture.line_length,
				&obj->texture.endian);
	}
}

void	init_xpm(t_data *data)
{
	int			i;
	t_objects	*obj;

	i = 0;
	while (i < data->obj_count)
	{
		obj = &data->parsed.obj[i];
		init_textures(data, obj);
		init_bump_map(data, obj);
		i++;
	}
}
