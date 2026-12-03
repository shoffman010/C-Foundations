NAME = libgnl.a
CC = cc
CFLAGS = -Wall -Wextra -Werror
AR = ar rcs
SRCS = get_next_line.c get_next_line_utils.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(AR) $@ $^

%.o: %.c get_next_line.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(NAME)
	mkdir -p .build
	@set -e; for size in 1 42 10000; do \
		$(CC) $(CFLAGS) -I. -D BUFFER_SIZE=$$size tests/smoke.c $(SRCS) -o .build/gnl-$$size; \
		./.build/gnl-$$size; \
	done

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME) .build/gnl-1 .build/gnl-42 .build/gnl-10000

.PHONY: all test clean fclean
