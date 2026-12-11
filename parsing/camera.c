/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbat <sbat@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 22:55:07 by obouchou          #+#    #+#             */
/*   Updated: 2025/10/25 11:03:46 by sbat             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

int	check_err_cam(t_camera *cam)
{
	if (!isinrange(cam->fov, 0, 180))
		return (0);
	if (!isinrange(cam->vector.x, -1.0, 1.0))
		return (0);
	if (!isinrange(cam->vector.y, -1.0, 1.0))
		return (0);
	if (!isinrange(cam->vector.z, -1.0, 1.0))
		return (0);
	return (1);
}

void	camera_vector_fov(char **line, t_data *data, int *i)
{
	int	j;

	j = 0;
	data->parsed.cam.vector.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.cam.vector.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.cam.vector.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "error in camera parsing");
	(*i)++;
	j = 0;
	data->parsed.cam.fov = ft_atoi(line[*i]);
	parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "error in camera parsing");
}

void	camera_position(char **line, t_data *data, int *i)
{
	int	j;

	j = 0;
	data->parsed.cam.cords.x = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.cam.cords.y = parse_number(line[*i], &j, data);
	skip_char(line[*i], ',', &j);
	data->parsed.cam.cords.z = parse_number(line[*i], &j, data);
	if (line[*i][j])
		exitandfree(1, "error in camera parsing");
	data->parsed.cam.save_cords.x = data->parsed.cam.cords.x;
	data->parsed.cam.save_cords.y = data->parsed.cam.cords.y;
	data->parsed.cam.save_cords.z = data->parsed.cam.cords.z;
	(*i)++;
}

void	parse_camera(char **line, t_data *data)
{
	int	i;

	i = 1;
	if (arr_size(line) != 4)
		exitandfree(1, "bad camera infos !\n");
	camera_position(line, data, &i);
	camera_vector_fov(line, data, &i);
	if (!check_err_cam(&data->parsed.cam))
		exitandfree(1, "error in camera parsing");
	data->parsed.cam.save_vector.x = data->parsed.cam.vector.x;
	data->parsed.cam.save_vector.y = data->parsed.cam.vector.y;
	data->parsed.cam.save_vector.z = data->parsed.cam.vector.z;
	data->parsed.cam.angle = 0.0f;
}
