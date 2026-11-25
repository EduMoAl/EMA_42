/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/13 12:00:00 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/21 09:28:52 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "headers.h"

char	*op_name(int key)
{
	static char	*names[12] = {"", "rra", "rrb", "rrr", "ra", "rb", "rr",
		"sa", "sb", "ss", "pa", "pb"};

	return (names[key]);
}

static void	print_count(t_algo *algo_ptr, int key)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (i < algo_ptr->sec_size)
		if (algo_ptr->sec[i++] == key)
			count++;
	ft_putstr_fd("  ", 2);
	ft_putstr_fd(op_name(key), 2);
	ft_putstr_fd(":  ", 2);
	ft_putnbr_fd(count, 2);
}

static void	print_disorder(double disorder)
{
	int	value;

	value = (int)(disorder * 10000 + 0.5);
	ft_putstr_fd("[bench] disorder:  ", 2);
	ft_putnbr_fd(value / 100, 2);
	ft_putchar_fd('.', 2);
	if (value % 100 < 10)
		ft_putchar_fd('0', 2);
	ft_putnbr_fd(value % 100, 2);
	ft_putstr_fd("%\n", 2);
}

static void	print_strategy(double disorder, int flag, int n)
{
	ft_putstr_fd("[bench] strategy:  ", 2);
	if (flag == QUADRATIC_METHOD)
		ft_putstr_fd("Simple / O(n^2)\n", 2);
	else if (flag == SQRT_METHOD)
		ft_putstr_fd("Medium / O(n√n)\n", 2);
	else if (flag == NLOGN_METHOD)
		ft_putstr_fd("Complex / O(n log n)\n", 2);
	else if (n <= 5)
		ft_putstr_fd("Adaptive / O(n)\n", 2);
	else if (disorder < 0.2)
		ft_putstr_fd("Adaptive / O(n + k log k)\n", 2);
	else
		ft_putstr_fd("Adaptive / O(n log n)\n", 2);
}

void	print_bench(t_algo *algo_ptr, double disorder, int flag)
{
	int	key;

	print_disorder(disorder);
	print_strategy(disorder, flag, algo_ptr->stack_size_a);
	ft_putstr_fd("[bench] total_ops:  ", 2);
	ft_putnbr_fd(algo_ptr->sec_size, 2);
	ft_putstr_fd("\n[bench]", 2);
	key = KEY_SA;
	while (key <= KEY_PB)
		print_count(algo_ptr, key++);
	ft_putstr_fd("\n[bench]", 2);
	key = KEY_RA;
	while (key <= KEY_RR)
		print_count(algo_ptr, key++);
	key = KEY_RRA;
	while (key <= KEY_RRR)
		print_count(algo_ptr, key++);
	ft_putstr_fd("\n", 2);
}
