NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror

SRCS = main.c adaptive.c add_algo.c algo_n.c algo_n_2.c algo_n_sqrt_n.c \
	algo_n_log_n.c aux_fun_algo_n_sqrt_n.c bench.c check_input.c \
	disorder_index.c errors.c push.c reverse_rotate.c rotate.c swap.c \
	strings_to_ints.c lis.c sort_extracted.c small_sort.c

OBJS = $(SRCS:.c=.o)

LIBFT = libft/libft.a

all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT): FORCE
	$(MAKE) -C libft

FORCE:

%.o: %.c headers.h libft/libft.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)
	$(MAKE) -C libft clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C libft fclean

re: fclean all

.PHONY: all clean fclean re
