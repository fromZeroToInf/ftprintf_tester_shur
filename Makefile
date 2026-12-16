PRINTF_DIR = ..
LIBFTPRINTF = $(PRINTF_DIR)/libftprintf.a
LIBFT =  $(PRINTF_DIR)/libft/libft.a

CC = cc
CFLAGS += -Wall -Wextra -g

TESTS_PRIVATE = $(wildcard tests/private_tests/test_*.c)
TESTS_PUBLIC= $(wildcard tests/public_tests/test_*.c)
TESTS_BONUS = $(wildcard tests/bonus_tests/test_*.c)

FTPRINTF_SRCS = $(wildcard $(PRINTF_DIR)/ft_*.c)

BINS_PRIVATE = $(patsubst tests/private_tests/%.c, bin/private/%, $(TESTS_PRIVATE))
BINS_PUBLIC = $(patsubst tests/public_tests/%.c, bin/public/%, $(TESTS_PUBLIC))
BINS_BONUS = $(patsubst tests/bonus_tests/%.c, bin/bonus/%, $(TESTS_BONUS))

all: $(BINS_PUBLIC)

private: $(BINS_PRIVATE)

bonus: $(BINS_BONUS)

build/tester.o: tester.c tester.h
	mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

bin/public/test_%: tests/public_tests/test_%.c build/tester.o tester.h $(LIBFTPRINTF) $(LIBFT)
	mkdir -p $(dir $@)
	rm -f $@
	$(CC) $(CFLAGS) $< build/tester.o $(LIBFTPRINTF) $(LIBFT) -o $@

bin/bonus/test_%: tests/bonus_tests/test_%.c build/tester.o tester.h $(LIBFTPRINTF) $(LIBFT)
	mkdir -p $(dir $@)
	rm -f $@
	$(CC) $(CFLAGS) $< build/tester.o $(LIBFTPRINTF) $(LIBFT) -o $@

bin/private/test_%: tests/private_tests/test_%.c build/tester.o tester.h $(LIBFTPRINTF) $(LIBFT)
	mkdir -p $(dir $@)
	rm -f $@
	$(CC) $(CFLAGS) $< build/tester.o $(LIBFTPRINTF) $(LIBFT) -o $@


$(LIBFT): $(PRINTF_DIR)/libft/libft.h
	$(MAKE) -C $(PRINTF_DIR)/libft/

$(LIBFTPRINTF): $(FTPRINTF_SRCS) $(PRINTF_DIR)/ft_printf.h
	$(MAKE) -C $(PRINTF_DIR)/

clean:
	rm -rf bin build
fclean: clean
	$(MAKE) -C ../ fclean
	$(MAKE) -C ../libft/ fclean

re: clean all
re2: clean private

.PHONY: all bonus clean re private
