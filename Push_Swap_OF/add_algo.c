/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_algo.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 16:28:45 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/07 16:55:10 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

int	add_algo(t_algo *algo_ptr, int key)
{
	int	*aux;

	if (algo_ptr->sec_size == algo_ptr->max_sec_size)
	{
		aux = malloc(sizeof(int) * (algo_ptr->max_sec_size) * 2);
		if (!aux)
			return (RETURN_ERROR);
		ft_memcpy(aux, algo_ptr->sec, (sizeof(int) * algo_ptr->max_sec_size));
		free(algo_ptr->sec);
		algo_ptr->sec = aux;
		algo_ptr->max_sec_size *= 2;
	}
	algo_ptr->sec[algo_ptr->sec_size] = key;
	algo_ptr->sec_size += 1;
	return (RETURN_OK);
}
