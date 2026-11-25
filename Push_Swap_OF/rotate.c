/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 14:16:55 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/07 16:53:58 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

int	rotate_a(t_algo *algo_ptr, int add_sec)
{
	int	first;
	int	i;

	if (algo_ptr->stack_size_a < 2)
		return (RETURN_OK);
	first = algo_ptr->stack_a[0];
	i = 0;
	while (i < algo_ptr->stack_size_a - 1)
	{
		algo_ptr->stack_a[i] = algo_ptr->stack_a[i + 1];
		i++;
	}
	algo_ptr->stack_a[algo_ptr->stack_size_a - 1] = first;
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_RA));
}

int	rotate_b(t_algo *algo_ptr, int add_sec)
{
	int	first;
	int	i;

	if (algo_ptr->stack_size_b < 2)
		return (RETURN_OK);
	first = algo_ptr->stack_b[0];
	i = 0;
	while (i < algo_ptr->stack_size_b - 1)
	{
		algo_ptr->stack_b[i] = algo_ptr->stack_b[i + 1];
		i++;
	}
	algo_ptr->stack_b[algo_ptr->stack_size_b - 1] = first;
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_RB));
}

int	rotate_both(t_algo *algo_ptr, int add_sec)
{
	if (algo_ptr->stack_size_a < 2 && algo_ptr->stack_size_b < 2)
		return (RETURN_OK);
	rotate_a(algo_ptr, ADD_SEC_FALSE);
	rotate_b(algo_ptr, ADD_SEC_FALSE);
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_RR));
}
