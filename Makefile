NAME= push_swap
CC= cc
SRCS= \
	src/main.c \
	src/algorithms/complex_sort.c \
	src/algorithms/adaptive_sort.c \
	src/algorithms/medium_sort.c \
	src/algorithms/simple_sort.c \
	src/analysis/coordinate_compression.c \
	src/analysis/disorder.c \
	src/algorithms/benchmark.c \
	src/Printf/ft_print.c \
	src/Printf/ft_printf.c \
	src/DPrintf/ft_dprint.c \
	src/DPrintf/ft_dprintf.c \
	src/parsing/parse_args.c \
	src/parsing/parse_numbers.c \
	src/parsing/validate_input.c \
	src/utils/error.c \
	src/Libft/ft_strncmp.c \
	src/operations/push.c \
	src/operations/reverse_rotate.c \
	src/operations/rotate.c \
	src/operations/swap.c \
	src/Libft/ft_lstnew.c \
	src/Libft/ft_lstadd_back.c \
	src/Libft/ft_lstclear.c \
	src/stack/stack_free.c \
	src/stack/stack_init.c \
	src/stack/stack_utils.c \
	src/Libft/ft_split.c \
	src/Libft/ft_lstlast.c \
	src/Libft/ft_lstdelone.c \
	src/Libft/ft_bzero.c \
	src/Libft/ft_substr.c \
	src/Libft/ft_strtrim.c \
	src/Libft/ft_memset.c \
	src/Libft/ft_strlcpy.c \
	src/Libft/ft_strlen.c \
	src/Libft/ft_strdup.c \
	src/Libft/ft_strchr.c

OBJS= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) -o $(NAME)

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
