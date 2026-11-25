/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   small_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:30:00 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/14 10:30:00 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static int	sort_three(t_algo *algo_ptr)
{
	int	*a;

	a = algo_ptr->stack_a;
	if (algo_ptr->stack_size_a == 2 && a[0] > a[1])
		return (swap_a(algo_ptr, ADD_SEC_TRUE));
	if (algo_ptr->stack_size_a != 3)
		return (RETURN_OK);
	if (a[0] > a[1] && a[0] > a[2])
	{
		if (rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	}
	else if (a[1] > a[0] && a[1] > a[2])
	{
		if (reverse_rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	}
	if (a[0] > a[1])
		return (swap_a(algo_ptr, ADD_SEC_TRUE));
	return (RETURN_OK);
}

static int	min_to_top(t_algo *algo_ptr)
{
	int	i;
	int	min;

	min = 0;
	i = 0;
	while (++i < algo_ptr->stack_size_a)
		if (algo_ptr->stack_a[i] < algo_ptr->stack_a[min])
			min = i;
	while (min > 0 && min <= algo_ptr->stack_size_a / 2)
	{
		if (rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
		min--;
	}
	while (min > 0 && min < algo_ptr->stack_size_a)
	{
		if (reverse_rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
		min++;
	}
	return (RETURN_OK);
}

int	sort_small(t_algo *algo_ptr)
{
	while (algo_ptr->stack_size_a > 3)
	{
		if (min_to_top(algo_ptr) == RETURN_ERROR
			|| push_b(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	}
	if (sort_three(algo_ptr) == RETURN_ERROR)
		return (RETURN_ERROR);
	while (algo_ptr->stack_size_b > 0)
		if (push_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	return (RETURN_OK);
}
