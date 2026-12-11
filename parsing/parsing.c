/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: obouchou <obouchou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 21:34:37 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/03 12:15:03 by obouchou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minirt.h"

static int	filename_check(char *name)
{
	int	i;

	i = (ft_strlen(name) - 1);
	if (name[i] == 't' && name[i - 1] == 'r' && name[i - 2] == '.' && name[i
			- 3] != '.')
		return (0);
	return (1);
}

int	read_file(int fd, t_data *datas)
{
	char	*buff;
	char	*data;
	int		r;
	int		size;

	size = 1024;
	buff = my_malloc(sizeof(char) * size, MALLOC_TMP);
	data = NULL;
	r = 1;
	while (r)
	{
		r = read(fd, buff, size);
		if (r < 0)
			return (0);
		buff[r] = 0;
		data = join_realloc(data, buff, MALLOC_TMP);
	}
	datas->lines = ft_split(data, '\n');
	return (1);
}

int	get_num_threads(void)
{
	long	num_threads;

	num_threads = sysconf(_SC_NPROCESSORS_ONLN);
	if (num_threads <= 0)
		return (8);
	return ((int)num_threads);
}

void	parsing(int ac, char **av, t_data *data)
{
	int	fd;

	if (ac != 2)
		exitandfree(1, "Invalid input !\n");
	if (filename_check(av[1]))
		exitandfree(1, "Filename format is not valid !\n");
	fd = open(av[1], O_RDONLY);
	if (fd == -1)
		exitandfree(1, "Failed to open file !\n");
	if (!read_file(fd, data))
		exitandfree(1, "Error in reading or allocating !\n");
	get_content(data);
	data->light = data->parsed.light;
	data->num_threads = get_num_threads();
	data->key.lasttouched = -2;
	close(fd);
}
