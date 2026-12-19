NAME = checker
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRCS = \
	checker_bonus.c \
	checker_exec_bonus.c \
	checker_read_bonus.c \
	../src/DPrintf/ft_dprint.c \
	../src/DPrintf/ft_dprintf.c \
	../src/parsing/parse_args.c \
	../src/parsing/parse_numbers.c \
	../src/parsing/validate_input.c \
	../src/utils/error.c \
	../src/Libft/ft_strncmp.c \
	../src/operations/push.c \
	../src/operations/reverse_rotate.c \
	../src/operations/rotate.c \
	../src/operations/swap.c \
	./GET_NEXT_LINE/get_next_line.c \
	./GET_NEXT_LINE/get_next_line_utils.c \
	../src/Libft/ft_lstnew.c \
	../src/Libft/ft_lstadd_back.c \
	../src/Libft/ft_lstclear.c \
	../src/stack/stack_free.c \
	../src/stack/stack_init.c \
	../src/stack/stack_utils.c \
	../src/Libft/ft_split.c \
	../src/Libft/ft_lstlast.c \
	../src/Libft/ft_lstdelone.c \
	../src/Libft/ft_bzero.c \
	../src/Libft/ft_substr.c \
	../src/Libft/ft_strtrim.c \
	../src/Libft/ft_memset.c \
	../src/Libft/ft_strlcpy.c

OBJS= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
