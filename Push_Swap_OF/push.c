/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 14:16:55 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/07 16:53:56 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

int	push_a(t_algo *algo_ptr, int add_sec)
{
	if (algo_ptr->stack_size_b < 1)
		return (RETURN_OK);
	algo_ptr->stack_size_a++;
	reverse_rotate_a(algo_ptr, ADD_SEC_FALSE);
	algo_ptr->stack_a[0] = algo_ptr->stack_b[0];
	rotate_b(algo_ptr, ADD_SEC_FALSE);
	algo_ptr->stack_size_b--;
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_PA));
}

int	push_b(t_algo *algo_ptr, int add_sec)
{
	if (algo_ptr->stack_size_a < 1)
		return (RETURN_OK);
	algo_ptr->stack_size_b++;
	reverse_rotate_b(algo_ptr, ADD_SEC_FALSE);
	algo_ptr->stack_b[0] = algo_ptr->stack_a[0];
	rotate_a(algo_ptr, ADD_SEC_FALSE);
	algo_ptr->stack_size_a--;
	if (add_sec == ADD_SEC_FALSE)
		return (RETURN_OK);
	return (add_algo(algo_ptr, KEY_PB));
}
