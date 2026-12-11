/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_toggle.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbat <sbat@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/01 00:53:32 by sbat              #+#    #+#             */
/*   Updated: 2026/01/01 01:02:59 by sbat             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	keyup(int key, t_data *data)
{
	if (key == ARROW_U)
		data->key.arrowu = 0;
	else if (key == ARROW_D)
		data->key.arrowd = 0;
	else if (key == ARROW_R)
		data->key.arrowr = 0;
	else if (key == ARROW_L)
		data->key.arrowl = 0;
	else if (key == W_KEY)
		data->key.w_key = 0;
	else if (key == S_KEY)
		data->key.s_key = 0;
	else if (key == A_KEY)
		data->key.a_key = 0;
	else if (key == D_KEY)
		data->key.d_key = 0;
	else if (key == Q_KEY)
		data->key.q_key = 0;
	else if (key == E_KEY)
		data->key.e_key = 0;
	else if (key == C_KEY)
		data->key.lasttouched = -2;
	else if (key == L_KEY)
		data->key.lasttouched = -3;
	return (0);
}

int	keydown(int key, t_data *data)
{
	if (key == ARROW_D)
		data->key.arrowd = 1;
	if (key == ARROW_U)
		data->key.arrowu = 1;
	if (key == ARROW_L)
		data->key.arrowl = 1;
	if (key == ARROW_R)
		data->key.arrowr = 1;
	if (key == W_KEY)
		data->key.w_key = 1;
	if (key == S_KEY)
		data->key.s_key = 1;
	if (key == A_KEY)
		data->key.a_key = 1;
	if (key == D_KEY)
		data->key.d_key = 1;
	if (key == Q_KEY)
		data->key.q_key = 1;
	if (key == E_KEY)
		data->key.e_key = 1;
	if (key == ESC)
		cleanup_and_exit(data, 0, "DONE\n");
	return (0);
}
