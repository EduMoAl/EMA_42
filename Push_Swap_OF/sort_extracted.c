/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_extracted.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:30:00 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/14 10:30:00 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static void	sort_copy(int *tmp, int k)
{
	int	i;
	int	j;
	int	value;

	i = 1;
	while (i < k)
	{
		value = tmp[i];
		j = i - 1;
		while (j >= 0 && tmp[j] > value)
		{
			tmp[j + 1] = tmp[j];
			j--;
		}
		tmp[j + 1] = value;
		i++;
	}
}

static int	index_of(int *tmp, int k, int value)
{
	int	i;

	i = 0;
	while (i < k && tmp[i] != value)
		i++;
	return (i);
}

int	sort_extracted(t_algo *algo_ptr)
{
	int	*tmp;
	int	k;
	int	i;

	k = algo_ptr->stack_size_b;
	if (k == 0)
		return (RETURN_OK);
	tmp = malloc(sizeof(int) * k);
	if (!tmp)
		return (RETURN_ERROR);
	ft_memcpy(tmp, algo_ptr->stack_b, sizeof(int) * k);
	sort_copy(tmp, k);
	i = -1;
	while (++i < k)
		algo_ptr->stack_b[i] = index_of(tmp, k, algo_ptr->stack_b[i]);
	if (quick_b(algo_ptr, 0, k) == RETURN_ERROR)
	{
		free(tmp);
		return (RETURN_ERROR);
	}
	i = -1;
	while (++i < k)
		algo_ptr->stack_a[i] = tmp[i];
	free(tmp);
	return (RETURN_OK);
}
