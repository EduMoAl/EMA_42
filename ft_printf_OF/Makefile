NAME		= libftprintf.a

CC			= cc
CFLAGS		= -Wall -Wextra -Werror

SRCS		= choose_mode.c ft_printf.c prtf_chars.c prtf_nums.c prtf_utilities.c
OBJS		= $(SRCS:.c=.o)
HEADER		= ft_printf.h

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c $(HEADER)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
