/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   aux_fun_algo_n_sqrt_n.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 14:08:19 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/08 14:57:13 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

int	aprox_sqrt_n(int n)
{
	int	i;

	i = 1;
	while ((i + 1) * (i + 1) <= n)
		i++;
	return (i);
}

int	rank(t_algo *algo_ptr)
{
	int	less_count;
	int	i;
	int	j;
	int	*aux;

	aux = malloc(sizeof(int) * algo_ptr->stack_size_a);
	if (!aux)
		return (RETURN_ERROR);
	i = 0;
	while (i < algo_ptr->stack_size_a)
	{
		less_count = 0;
		j = 0;
		while (j < algo_ptr->stack_size_a)
			if (algo_ptr->stack_a[j++] < algo_ptr->stack_a[i])
				less_count++;
		aux[i] = less_count;
		i++;
	}
	free(algo_ptr->stack_a);
	algo_ptr->stack_a = aux;
	return (RETURN_OK);
}
