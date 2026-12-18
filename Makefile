NAME = push_swap

CC = cc
CFLAGS = -Wall -Wextra -Werror -Iinclude -Isrc/Libft -Isrc/Printf -Isrc/DPrintf
RM = rm -f

LIBFT_DIR = src/Libft
LIBFT = $(LIBFT_DIR)/libft.a

PRINTF_DIR = src/Printf
PRINTF = $(PRINTF_DIR)/libftprintf.a

DPRINTF_DIR = src/DPrintf
DPRINTF = $(DPRINTF_DIR)/libftdprintf.a

SRCS = push_swap.c \
       src/algorithms/adaptive_sort.c \
       src/algorithms/complex_sort.c \
       src/algorithms/medium_sort.c \
       src/algorithms/simple_sort.c \
       src/analysis/coordinate_compression.c \
       src/operations/push.c \
       src/operations/reverse_rotate.c \
       src/operations/rotate.c \
       src/operations/swap.c \
       src/parsing/parse_args.c \
       src/stack/stack_init.c \
       src/stack/stack_free.c \
       src/stack/stack_utils.c \
       src/utils/error.c \
       src/analysis/disorder.c \
       src/benchmark/benchmark.c

OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(LIBFT) $(PRINTF) $(DPRINTF) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) $(PRINTF) $(DPRINTF) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(PRINTF):
	$(MAKE) -C $(PRINTF_DIR)

$(DPRINTF):
	$(MAKE) -C $(DPRINTF_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

clean:
	$(MAKE) -C $(LIBFT_DIR) clean
	$(MAKE) -C $(PRINTF_DIR) clean
	$(MAKE) -C $(DPRINTF_DIR) clean
	$(RM) $(OBJS) $(DEPS)

fclean: clean
	$(MAKE) -C $(LIBFT_DIR) fclean
	$(MAKE) -C $(PRINTF_DIR) fclean
	$(MAKE) -C $(DPRINTF_DIR) fclean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
