/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 14:16:55 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/07 16:54:02 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

int	swap_a(t_algo *algo_ptr, int add_sec)
{
	int	tmp;

	if (algo_ptr->stack_size_a < 2)
		return (RETURN_OK);
	tmp = algo_ptr->stack_a[0];
	algo_ptr->stack_a[0] = algo_ptr->stack_a[1];
	algo_ptr->stack_a[1] = tmp;
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_SA));
}

int	swap_b(t_algo *algo_ptr, int add_sec)
{
	int	tmp;

	if (algo_ptr->stack_size_b < 2)
		return (RETURN_OK);
	tmp = algo_ptr->stack_b[0];
	algo_ptr->stack_b[0] = algo_ptr->stack_b[1];
	algo_ptr->stack_b[1] = tmp;
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_SB));
}

int	swap_both(t_algo *algo_ptr, int add_sec)
{
	if (algo_ptr->stack_size_a < 2 && algo_ptr->stack_size_b < 2)
		return (RETURN_OK);
	swap_a(algo_ptr, ADD_SEC_FALSE);
	swap_b(algo_ptr, ADD_SEC_FALSE);
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_SS));
}
