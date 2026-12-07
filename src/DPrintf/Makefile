NAME = libftdprintf.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRCS = ft_dprintf.c ft_dprint.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)
%.o: %.c ft_dprintf.h
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS)
fclean: clean
	rm -f $(NAME)
re: fclean all

.PHONY: all clean fclean re
.SECONDARY: $(OBJS)
