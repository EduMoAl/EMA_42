/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder_index.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 09:42:04 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/21 09:21:38 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

double	disorder_index(t_algo *algo_ptr)
{
	long int	mistakes;
	long int	total_pairs;
	int			i;
	int			j;

	total_pairs = 0;
	mistakes = 0;
	i = 0;
	while (i < algo_ptr->stack_size_a - 1)
	{
		j = i + 1;
		while (j < algo_ptr->stack_size_a)
		{
			total_pairs += 1;
			if (algo_ptr->stack_a[i] > algo_ptr->stack_a[j])
				mistakes += 1;
			j++;
		}
		i++;
	}
	if (total_pairs == 0)
		return (0);
	return (mistakes * 1.0 / total_pairs);
}
