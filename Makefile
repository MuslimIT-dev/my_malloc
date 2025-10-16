NAME := memory_test
CC := gcc
CFLAGS := -Wall -Wextra -Werror -I. -g
LDFLAGS	:= -lpthread

SRCS :=	main.c \
			my_malloc.c \
			my_calloc.c \
			my_free.c \
			my_realloc.c \
			rb_tree.c

OBJS := $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS) $(LDFLAGS)

%.o: %.c memory.h rb_tree.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re