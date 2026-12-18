
NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude -Isrc/Libft -Isrc/DPrintf
RM = rm -f

# Sub-libraries
LIBFT_DIR = src/Libft
LIBFT = $(LIBFT_DIR)/libft.a

DPRINTF_DIR = src/DPrintf
DPRINTF = $(DPRINTF_DIR)/libftdprintf.a

# Source files
SRCS = push_swap.c \
	src/parsing/parse_args.c \
	src/parsing/parse_numbers.c \
	src/parsing/validate_input.c \
	src/algorithms/adaptive_sort.c \
	src/algorithms/complex_sort.c \
	src/algorithms/medium_sort.c \
	src/algorithms/simple_sort.c \
	src/analysis/coordinate_compression.c \
	src/analysis/disorder.c \
	src/operations/push.c \
	src/operations/reverse_rotate.c \
	src/operations/rotate.c \
	src/operations/swap.c \
	src/stack/stack_init.c \
	src/stack/stack_free.c \
	src/stack/stack_utils.c \
	src/utils/error.c \
	src/benchmark/benchmark.c

OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(LIBFT) $(DPRINTF) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(DPRINTF) -o $(NAME)

$(LIBFT):
	@$(MAKE) -C $(LIBFT_DIR)

$(DPRINTF):
	@$(MAKE) -C $(DPRINTF_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

clean:
	@$(MAKE) -C $(LIBFT_DIR) clean
	@$(MAKE) -C $(DPRINTF_DIR) clean
	$(RM) $(OBJS) $(DEPS)

fclean: clean
	@$(MAKE) -C $(LIBFT_DIR) fclean
	@$(MAKE) -C $(DPRINTF_DIR) fclean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
