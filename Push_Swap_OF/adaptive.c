/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/08 16:39:37 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/14 09:40:28 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static int	count_words(char const *s, char c)
{
	int	new_wrd;
	int	i;
	int	retval;

	retval = 0;
	new_wrd = 1;
	i = 0;
	while (s[i])
	{
		if (s[i] == c)
			new_wrd = 1;
		if (s[i] != c)
		{
			if (new_wrd == 1)
				retval += 1;
			new_wrd = 0;
		}
		i++;
	}
	return (retval);
}

static char	*join_arg(char *new, char *arg)
{
	char	*tmp;

	if (count_words(arg, ' ') == 0)
	{
		free(new);
		return (NULL);
	}
	tmp = ft_strjoin(new, arg);
	free(new);
	if (!tmp)
		return (NULL);
	new = ft_strjoin(tmp, " ");
	free(tmp);
	return (new);
}

int	split_input(char ***array, int argc)
{
	char	*new;
	int		i;

	new = malloc(sizeof(char));
	if (new)
		new[0] = '\0';
	i = 1;
	while (new && i < argc)
	{
		new = join_arg(new, (*array)[i]);
		i++;
	}
	*array = NULL;
	if (!new)
		return (-1);
	i = count_words(new, ' ');
	*array = ft_split(new, ' ');
	free(new);
	if (!*array)
		return (-1);
	return (i);
}

int	check_input(char **array, int *flag, int *bench)
{
	int	i;

	i = 0;
	*flag = ADAPTIVE_METHOD;
	*bench = BENCH_FALSE;
	while (array[i] && is_valid_number(array[i]) == 0 && i < 2)
	{
		if (!(choose_flag(array[i]) != NO_METHOD
				|| is_bench(array[i]) == BENCH_TRUE))
			return (-1);
		if (choose_flag(array[i]) != NO_METHOD)
			*flag = choose_flag(array[i]);
		if (is_bench(array[i]) == BENCH_TRUE)
			*bench = BENCH_TRUE;
		i++;
	}
	if (all_valid(&array[i]) == RETURN_ERROR)
		return (-1);
	return (i);
}

int	adaptive(t_algo *algo_ptr, double disorder)
{
	if (algo_ptr->stack_size_a <= 5)
		return (sort_small(algo_ptr));
	if (disorder < 0.2)
		return (algo_n(algo_ptr));
	return (algo_n_log_n(algo_ptr));
}
