NAME = libftprintf.a
TEST_NAME = unit_tests

CC = gcc
CFLAGS = -Wall -Wextra -Werror
AR = ar rcs
RM = rm -f

SRCS = print_fig.c\
       print_char_str.c\
       ft_toupper.c\
       ft_printf.c\
OBJS = $(SRCS:.c=.o)

TEST_SRCS = CUnit_test/test_main.c\
            CUnit_test/test_suite1.c\
TEST_OBJS = $(TEST_SRCS:.c=.o)

%.o:%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	$(AR) $@ $^

$(TEST_NAME): $(OBJS) $(TEST_OBJS)
	$(CC) $(CFLAGS) -lcunit -I. -o $@ $^

all: $(NAME)

ctest: $(TEST_NAME)

run_test:
	./$(TEST_NAME)

clean:
	$(RM) $(OBJS) $(TEST_OBJS)

fclean: clean
	$(RM) $(NAME) $(TEST_NAME)

re : fclean all

.PHONY: all ctest run_test clean fclean re