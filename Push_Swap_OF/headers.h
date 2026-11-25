/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   headers.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: emoraga <emoraga@student.42barcelona.      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/07 16:10:58 by emoraga           #+#    #+#             */
/*   Updated: 2026/11/08 17:47:08 by emoraga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef HEADERS_H
# define HEADERS_H

# define KEY_RRA 1
# define KEY_RRB 2
# define KEY_RRR 3
# define KEY_RA 4
# define KEY_RB 5
# define KEY_RR 6
# define KEY_SA 7
# define KEY_SB 8
# define KEY_SS 9
# define KEY_PA 10
# define KEY_PB 11

# define ADD_SEC_TRUE 1
# define ADD_SEC_FALSE 0

# define RETURN_OK 0
# define RETURN_ERROR 1

# define NO_METHOD 0
# define QUADRATIC_METHOD 1
# define SQRT_METHOD 2
# define NLOGN_METHOD 3
# define ADAPTIVE_METHOD 4

# define BENCH_TRUE 1
# define BENCH_FALSE 0

# include <stdlib.h>
# include <unistd.h>
# include "libft/libft.h"

typedef struct s_algo
{
	int	*stack_a;
	int	*stack_b;
	int	stack_size_a;
	int	stack_size_b;
	int	*sec;
	int	sec_size;
	int	max_sec_size;
}	t_algo;

int		add_algo(t_algo *algo_ptr, int key);
int		reverse_rotate_a(t_algo *algo_ptr, int add_sec);
int		reverse_rotate_b(t_algo *algo_ptr, int add_sec);
int		reverse_rotate_both(t_algo *algo_ptr, int add_sec);
int		rotate_a(t_algo *algo_ptr, int add_sec);
int		rotate_b(t_algo *algo_ptr, int add_sec);
int		rotate_both(t_algo *algo_ptr, int add_sec);
int		swap_a(t_algo *algo_ptr, int add_sec);
int		swap_b(t_algo *algo_ptr, int add_sec);
int		swap_both(t_algo *algo_ptr, int add_sec);
int		push_a(t_algo *algo_ptr, int add_sec);
int		push_b(t_algo *algo_ptr, int add_sec);
double	disorder_index(t_algo *algo_ptr);
int		algo_n_2(t_algo *algo_ptr);
int		algo_n_sqrt_n(t_algo *algo_ptr);
int		aprox_sqrt_n(int n);
int		rank(t_algo *algo_ptr);
int		algo_n(t_algo *algo_ptr);
int		algo_n_log_n(t_algo *algo_ptr);
int		quick_b(t_algo *algo_ptr, int lo, int n);
int		*lis_marks(int *a, int n);
int		sort_extracted(t_algo *algo_ptr);
int		sort_small(t_algo *algo_ptr);
int		adaptive(t_algo *algo_ptr, double disorder);
int		choose_flag(char *str);
int		is_bench(char *str);
int		check_input(char **array, int *flag, int *bench);
int		split_input(char ***array, int argc);
int		has_duplicates(int *a, int size);
char	*op_name(int key);
void	print_bench(t_algo *algo_ptr, double disorder, int flag);
int		is_valid_number(char *str);
int		all_valid(char **array);
int		print_error(char **array, int *a, int *b);
void	free_split(char **array);
void	strings_to_ints(char **strings, int *a, int *b, int size);
#endif
