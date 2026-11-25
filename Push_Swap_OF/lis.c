/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 10:30:00 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/14 10:30:00 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static void	lis_tables(int *a, int n, int *len, int *prev)
{
	int	i;
	int	j;

	i = 0;
	while (i < n)
	{
		len[i] = 1;
		prev[i] = -1;
		j = 0;
		while (j < i)
		{
			if (a[j] < a[i] && len[j] + 1 > len[i])
			{
				len[i] = len[j] + 1;
				prev[i] = j;
			}
			j++;
		}
		i++;
	}
}

static void	lis_mark(int *len, int *prev, int *marks, int n)
{
	int	i;
	int	best;

	best = 0;
	i = 1;
	while (i < n)
	{
		if (len[i] > len[best])
			best = i;
		i++;
	}
	while (best != -1)
	{
		marks[best] = 1;
		best = prev[best];
	}
}

int	*lis_marks(int *a, int n)
{
	int	*len;
	int	*prev;
	int	*marks;

	len = malloc(sizeof(int) * n);
	prev = malloc(sizeof(int) * n);
	marks = ft_calloc(n, sizeof(int));
	if (len && prev && marks)
	{
		lis_tables(a, n, len, prev);
		lis_mark(len, prev, marks, n);
	}
	else
	{
		free(marks);
		marks = NULL;
	}
	free(len);
	free(prev);
	return (marks);
}
