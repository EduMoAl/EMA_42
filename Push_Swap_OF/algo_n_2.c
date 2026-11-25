/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_n_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 09:35:32 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/08 16:28:13 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static int	find_min(int *vect, int size_vect)
{
	int	i;
	int	min_val;
	int	retval;

	min_val = vect[0];
	i = 0;
	retval = 0;
	while (i < size_vect)
	{
		if (vect[i] < min_val)
		{
			min_val = vect[i];
			retval = i;
		}
		i++;
	}
	return (retval);
}

static int	rotate(int min_index, t_algo *algo_ptr)
{
	int	error_var;

	if (min_index > algo_ptr->stack_size_a / 2)
	{
		while (min_index++ < algo_ptr->stack_size_a)
		{
			error_var = reverse_rotate_a(algo_ptr, ADD_SEC_TRUE);
			if (error_var == RETURN_ERROR)
				return (RETURN_ERROR);
		}
	}
	else
	{
		while (min_index-- > 0)
		{
			error_var = rotate_a(algo_ptr, ADD_SEC_TRUE);
			if (error_var == RETURN_ERROR)
				return (RETURN_ERROR);
		}
	}
	return (RETURN_OK);
}

int	algo_n_2(t_algo *algo_ptr)
{
	int	min_index;
	int	error_var;

	while (disorder_index(algo_ptr) != 0)
	{
		min_index = find_min(algo_ptr->stack_a, algo_ptr->stack_size_a);
		error_var = rotate(min_index, algo_ptr);
		if (error_var == RETURN_ERROR)
			return (RETURN_ERROR);
		error_var = push_b(algo_ptr, ADD_SEC_TRUE);
		if (error_var == RETURN_ERROR)
			return (RETURN_ERROR);
	}
	while (0 < algo_ptr->stack_size_b)
	{
		error_var = push_a(algo_ptr, ADD_SEC_TRUE);
		if (error_var == RETURN_ERROR)
			return (RETURN_ERROR);
	}
	return (RETURN_OK);
}
