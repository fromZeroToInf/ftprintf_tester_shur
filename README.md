![panda.png][Panda.png]
# ftprintf_tester

A small tester for the 42 project **ft_printf**. It compares your `ft_printf` with the real `printf` from the standard library (via `snprintf`).

## Setup

Clone the tester into your ft_printf project folder, next to your `Makefile` and `ft_printf.h`:

```
ft_printf/
├── Makefile
├── ft_printf.h
├── libft/
└── ftprintf_tester/   ← here
```

Requirements: your Makefile builds `libftprintf.a`, and `ft_printf.h` contains the prototype of `ft_printf`.

## Usage

Inside `ftprintf_tester`:

```sh
sh public_tests.sh    # mandatory part, optional bonus and more tests from Tripouille.
```

## What is tested

For every case, both the **output** (byte by byte, including `'\0'`) and the **return value** are compared with `snprintf`.

- **Mandatory part:** `%c %s %p %d %i %u %x %X %%` without flags, including edge cases such as `INT_MIN`, `UINT_MAX`, `ULONG_MAX`, `NULL` for `%s` and `%p`, and mixed format strings with several arguments.
- **Bonus part:** all combinations of the flags `-0.# +` with field width and precision.

The reference is glibc (Linux). On macOS some outputs differ, e.g. `%p` with `NULL`.

## Memory leaks

Single tests can be checked with valgrind:

```sh
make && valgrind --leak-check=full ./bin/public/test_ft_printf_mixed
```

