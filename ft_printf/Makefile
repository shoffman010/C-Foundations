NAME = libftprintf.a
AR = ar rcs
CC = cc
CFLAGS = -Wall -Wextra -Werror
LIBFT_DIR = ../libft
LIBFT = $(LIBFT_DIR)/libft.a
SRC_DIR = src
INCLUDE_DIR = include
TEST_DIR = tests
TEST_NAME = $(TEST_DIR)/ft_printf_tests
TEST_SRC = $(TEST_DIR)/ft_printf_tests.c

SRCS = \
	$(SRC_DIR)/ft_printf.c \
	$(SRC_DIR)/specifier_c_s.c \
	$(SRC_DIR)/specifier_nums.c

OBJS = $(SRCS:.c=.o)

INCLUDES = -I$(INCLUDE_DIR) -I$(LIBFT_DIR)

all: $(NAME)
$(LIBFT): $(wildcard $(LIBFT_DIR)/ft_*.c) $(LIBFT_DIR)/libft.h
	$(MAKE) -C $(LIBFT_DIR)

$(NAME): $(OBJS) $(LIBFT)
	cp $(LIBFT) $(NAME)
	$(AR) $(NAME) $(OBJS)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c $(INCLUDE_DIR)/ft_printf.h \
	$(LIBFT_DIR)/libft.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean test-clean
	$(RM) $(NAME)

re: fclean
	$(MAKE) all

test: $(NAME)
	$(CC) $(CFLAGS) $(INCLUDES) $(TEST_SRC) $(NAME) -o $(TEST_NAME)
	./$(TEST_NAME)

test-clean:
	$(RM) $(TEST_NAME)

.PHONY: all clean fclean re test test-clean
