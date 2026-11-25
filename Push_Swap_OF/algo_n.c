/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_n.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 10:00:00 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/13 10:00:00 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static int	min_index(t_algo *algo_ptr)
{
	int	i;
	int	retval;

	i = 0;
	retval = 0;
	while (i < algo_ptr->stack_size_a)
	{
		if (algo_ptr->stack_a[i] < algo_ptr->stack_a[retval])
			retval = i;
		i++;
	}
	return (retval);
}

static int	rotate_to_top(t_algo *algo_ptr, int index)
{
	if (index > algo_ptr->stack_size_a / 2)
	{
		while (index++ < algo_ptr->stack_size_a)
			if (reverse_rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
	}
	else
		while (index-- > 0)
			if (rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
	return (RETURN_OK);
}

static int	extract(t_algo *algo_ptr, int *marks)
{
	int	i;
	int	n;
	int	error_var;

	n = algo_ptr->stack_size_a;
	i = 0;
	while (i < n)
	{
		if (marks[i])
			error_var = rotate_a(algo_ptr, ADD_SEC_TRUE);
		else
			error_var = push_b(algo_ptr, ADD_SEC_TRUE);
		if (error_var == RETURN_ERROR)
			return (RETURN_ERROR);
		i++;
	}
	return (RETURN_OK);
}

static int	merge_back(t_algo *algo_ptr, int k)
{
	int	rem;

	while (k-- > 0)
		if (push_b(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	rem = algo_ptr->stack_size_a;
	while (algo_ptr->stack_size_b > 0)
	{
		if (rem > 0 && algo_ptr->stack_a[algo_ptr->stack_size_a - 1]
			> algo_ptr->stack_b[0])
		{
			if (reverse_rotate_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
				return (RETURN_ERROR);
			rem--;
		}
		else if (push_a(algo_ptr, ADD_SEC_TRUE) == RETURN_ERROR)
			return (RETURN_ERROR);
	}
	return (rotate_to_top(algo_ptr, min_index(algo_ptr)));
}

int	algo_n(t_algo *algo_ptr)
{
	int	*marks;
	int	k;
	int	error_var;

	if (rotate_to_top(algo_ptr, min_index(algo_ptr)) == RETURN_ERROR)
		return (RETURN_ERROR);
	if (disorder_index(algo_ptr) == 0)
		return (RETURN_OK);
	marks = lis_marks(algo_ptr->stack_a, algo_ptr->stack_size_a);
	if (!marks)
		return (RETURN_ERROR);
	error_var = extract(algo_ptr, marks);
	free(marks);
	k = algo_ptr->stack_size_b;
	if (error_var == RETURN_OK)
		error_var = sort_extracted(algo_ptr);
	if (error_var == RETURN_OK)
		error_var = merge_back(algo_ptr, k);
	return (error_var);
}
