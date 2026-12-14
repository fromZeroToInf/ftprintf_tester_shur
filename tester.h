#ifndef TESTER_H
# define TESTER_H
# include <stdio.h>
# include "../ft_printf.h"
# include <string.h>
# include <limits.h>
# include <unistd.h>
# define ARRAY_LEN(arr) ((int)(sizeof(arr) / sizeof((arr)[0])))
# define GREEN "\033[32m"
# define RED   "\033[31m"
# define RESET "\033[0m"
# define FN_WIDTH "50"
/* typedef struct t */
/* { */

/* }	test; */
int		stop_capture(char *buf, size_t size);
int		start_capture(void);

int		assert_int(int exp, int res);
void	print_details(const char *funcname, const char *input, const char *exp, const char *res, int testcase);
void	print_parse_rules(const char *func, const char *input, const char *exp, t_parse_rules *t, int testcase);
void	print_test(const char *func, int correct, int total);
int		assert_ulong(void *exp, void *res);
int		get_tval(t_parse_rules *t, int state);
int		parse_rule_checker(t_parse_rules *t, char *positivs);
#endif
