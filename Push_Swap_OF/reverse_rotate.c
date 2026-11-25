/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 16:23:56 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/08 08:33:06 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "headers.h"

int	reverse_rotate_a(t_algo *algo_ptr, int add_sec)
{
	int	last;
	int	i;

	if (algo_ptr->stack_size_a < 2)
		return (RETURN_OK);
	last = algo_ptr->stack_a[algo_ptr->stack_size_a - 1];
	i = algo_ptr->stack_size_a - 1;
	while (i > 0)
	{
		algo_ptr->stack_a[i] = algo_ptr->stack_a[i - 1];
		i--;
	}
	algo_ptr->stack_a[0] = last;
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_RRA));
}

int	reverse_rotate_b(t_algo *algo_ptr, int add_sec)
{
	int	last;
	int	i;

	if (algo_ptr->stack_size_b < 2)
		return (RETURN_OK);
	last = algo_ptr->stack_b[algo_ptr->stack_size_b - 1];
	i = algo_ptr->stack_size_b - 1;
	while (i > 0)
	{
		algo_ptr->stack_b[i] = algo_ptr->stack_b[i - 1];
		i--;
	}
	algo_ptr->stack_b[0] = last;
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_RRB));
}

int	reverse_rotate_both(t_algo *algo_ptr, int add_sec)
{
	if (algo_ptr->stack_size_a < 2 && algo_ptr->stack_size_b < 2)
		return (RETURN_OK);
	reverse_rotate_a(algo_ptr, ADD_SEC_FALSE);
	reverse_rotate_b(algo_ptr, ADD_SEC_FALSE);
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_RRR));
}
