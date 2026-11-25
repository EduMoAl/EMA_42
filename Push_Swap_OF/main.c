/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/14 09:22:15 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

static int	init_algo(t_algo *algo_ptr, char **nums)
{
	int	size;

	size = 0;
	while (nums[size])
		size++;
	algo_ptr->stack_a = malloc(sizeof(int) * size);
	algo_ptr->stack_b = malloc(sizeof(int) * size);
	algo_ptr->sec = malloc(sizeof(int));
	algo_ptr->stack_size_a = size;
	algo_ptr->stack_size_b = 0;
	algo_ptr->sec_size = 0;
	algo_ptr->max_sec_size = 1;
	if (algo_ptr->stack_a && algo_ptr->stack_b && algo_ptr->sec)
	{
		strings_to_ints(nums, algo_ptr->stack_a, algo_ptr->stack_b, size);
		if (!has_duplicates(algo_ptr->stack_a, size))
			return (RETURN_OK);
	}
	free(algo_ptr->stack_a);
	free(algo_ptr->stack_b);
	free(algo_ptr->sec);
	return (RETURN_ERROR);
}

static int	run_method(t_algo *algo_ptr, int flag, double disorder)
{
	if (flag == QUADRATIC_METHOD)
		return (algo_n_2(algo_ptr));
	if (flag == SQRT_METHOD)
		return (algo_n_sqrt_n(algo_ptr));
	if (flag == NLOGN_METHOD)
		return (algo_n_log_n(algo_ptr));
	return (adaptive(algo_ptr, disorder));
}

static void	print_ops(t_algo *algo_ptr)
{
	int	i;

	i = 0;
	while (i < algo_ptr->sec_size)
		ft_putendl_fd(op_name(algo_ptr->sec[i++]), 1);
}

static int	solve(t_algo *algo_ptr, int flag, int bench)
{
	double	disorder;
	int		error_var;

	disorder = disorder_index(algo_ptr);
	error_var = RETURN_OK;
	if (disorder != 0)
		error_var = run_method(algo_ptr, flag, disorder);
	if (error_var == RETURN_OK)
		print_ops(algo_ptr);
	if (error_var == RETURN_OK && bench == BENCH_TRUE)
		print_bench(algo_ptr, disorder, flag);
	free(algo_ptr->stack_a);
	free(algo_ptr->stack_b);
	free(algo_ptr->sec);
	return (error_var);
}

int	main(int argc, char **argv)
{
	t_algo	algo;
	int		flag;
	int		bench;
	int		first;

	if (argc < 2)
		return (0);
	split_input(&argv, argc);
	if (!argv)
		return (print_error(NULL, NULL, NULL));
	first = check_input(argv, &flag, &bench);
	if (first == -1)
		return (print_error(argv, NULL, NULL));
	if (argv[first] == NULL)
	{
		free_split(argv);
		return (0);
	}
	if (init_algo(&algo, &argv[first]) == RETURN_ERROR)
		return (print_error(argv, NULL, NULL));
	free_split(argv);
	if (solve(&algo, flag, bench) == RETURN_ERROR)
		return (print_error(NULL, NULL, NULL));
	return (0);
}
