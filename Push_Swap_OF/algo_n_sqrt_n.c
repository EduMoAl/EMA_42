/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_n_sqrt_n.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 13:05:32 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/08 15:12:53 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static int	push_next_block(t_algo *algo_ptr, int block_size, int block_num)
{
	int	min;
	int	max;
	int	elem_pushed;

	min = block_size * block_num;
	max = block_size * (block_num + 1);
	elem_pushed = 0;
	while (elem_pushed < block_size && algo_ptr->stack_size_a > 0)
	{
		if (algo_ptr->stack_a[0] < min || algo_ptr->stack_a[0] >= max)
		{
			if (rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
		}
		else
		{
			if (push_b(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
			elem_pushed++;
		}
	}
	return (RETURN_OK);
}

static int	get_max_from_b(t_algo *algo_ptr)
{
	int	i;
	int	max_val;
	int	max_val_index;

	i = 0;
	max_val_index = 0;
	max_val = algo_ptr->stack_b[0];
	while (i < algo_ptr->stack_size_b)
	{
		if (algo_ptr->stack_b[i] > max_val)
		{
			max_val = algo_ptr->stack_b[i];
			max_val_index = i;
		}
		i++;
	}
	return (max_val_index);
}

static int	rotate(t_algo *algo_ptr, int max_index)
{
	if (max_index > algo_ptr->stack_size_b / 2)
	{
		while (max_index++ < algo_ptr->stack_size_b)
			if (reverse_rotate_b(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
	}
	else
		while (max_index-- > 0)
			if (rotate_b(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
	return (RETURN_OK);
}

int	algo_n_sqrt_n(t_algo *algo_ptr)
{
	int	block_size;
	int	i;

	if (rank(algo_ptr) == RETURN_ERROR)
		return (RETURN_ERROR);
	block_size = aprox_sqrt_n(algo_ptr->stack_size_a);
	i = 0;
	while (algo_ptr->stack_size_a > 0)
		if (push_next_block(algo_ptr, block_size, i++) == RETURN_ERROR)
			return (RETURN_ERROR);
	while (algo_ptr->stack_size_b > 0)
	{
		if (rotate(algo_ptr, get_max_from_b(algo_ptr)) == RETURN_ERROR)
			return (RETURN_ERROR);
		if (push_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	}
	return (RETURN_OK);
}
