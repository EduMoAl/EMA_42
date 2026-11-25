/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_n_log_n.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 10:00:00 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/13 10:00:00 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static int	partition_a(t_algo *algo_ptr, int pivot, int to_push)
{
	int	rot;

	rot = 0;
	while (to_push > 0)
	{
		if (algo_ptr->stack_a[0] < pivot)
		{
			if (push_b(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
			to_push--;
		}
		else if (rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
		else
			rot++;
	}
	while (rot-- > 0)
		if (reverse_rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	return (RETURN_OK);
}

static int	partition_b(t_algo *algo_ptr, int pivot, int to_push)
{
	int	rot;

	rot = 0;
	while (to_push > 0)
	{
		if (algo_ptr->stack_b[0] >= pivot)
		{
			if (push_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
			to_push--;
		}
		else if (rotate_b(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
		else
			rot++;
	}
	while (rot-- > 0)
		if (reverse_rotate_b(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	return (RETURN_OK);
}

static int	quick_a(t_algo *algo_ptr, int lo, int n)
{
	if (n <= 1)
		return (RETURN_OK);
	if (n == 2)
	{
		if (algo_ptr->stack_a[0] > algo_ptr->stack_a[1])
			return (swap_a(algo_ptr, ADD_SEC_TRUE));
		return (RETURN_OK);
	}
	if (partition_a(algo_ptr, lo + n / 2, n / 2) == RETURN_ERROR)
		return (RETURN_ERROR);
	if (quick_a(algo_ptr, lo + n / 2, n - n / 2) == RETURN_ERROR)
		return (RETURN_ERROR);
	return (quick_b(algo_ptr, lo, n / 2));
}

int	quick_b(t_algo *algo_ptr, int lo, int n)
{
	if (n == 0)
		return (RETURN_OK);
	if (partition_b(algo_ptr, lo + n / 2, n - n / 2) == RETURN_ERROR)
		return (RETURN_ERROR);
	if (quick_a(algo_ptr, lo + n / 2, n - n / 2) == RETURN_ERROR)
		return (RETURN_ERROR);
	return (quick_b(algo_ptr, lo, n / 2));
}

int	algo_n_log_n(t_algo *algo_ptr)
{
	if (rank(algo_ptr) == RETURN_ERROR)
		return (RETURN_ERROR);
	return (quick_a(algo_ptr, 0, algo_ptr->stack_size_a));
}
