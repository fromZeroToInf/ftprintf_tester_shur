#include "../ft_printf.h"
#include "../libft/libft.h"
#include <sys/types.h>
#include <unistd.h>
#include "tester.h"

static int	g_saved_stdout = -1;
static int	g_pipe[2] = {-1, -1};

int	start_capture(void)
{
	fflush(stdout);
	if (pipe(g_pipe) == -1)
		return (-1);
	g_saved_stdout = dup(STDOUT_FILENO);
	if (g_saved_stdout == -1 || dup2(g_pipe[1], STDOUT_FILENO) == -1)
	{
		close(g_pipe[0]);
		close(g_pipe[1]);
		if (g_saved_stdout != -1)
			close(g_saved_stdout);
		return (-1);
	}
	close(g_pipe[1]);
	return (0);
}

int	stop_capture(char *buf, size_t size)
{
	size_t	total;
	ssize_t	n;

	fflush(stdout);
	dup2(g_saved_stdout, STDOUT_FILENO);
	close(g_saved_stdout);
	total = 0;
	while (total < size - 1)
	{
		n = read(g_pipe[0], buf + total, size - 1 - total);
		if (n <= 0)
			break ;
		total += n;
	}
	close(g_pipe[0]);
	buf[total] = '\0';
	return ((int) total);
}

int	assert_int(int exp, int res)
{
	if (exp == res)
		return (1);
	return (0);
}

int	assert_ulong(void *exp, void *res)
{
	unsigned long	a = (unsigned long) exp;
	unsigned long	b = (unsigned long) res;

	if (a == b)
		return (1);
	return (0);
}

void	print_details(const char *funcname, const char *input, const char *exp, const char *res, int testcase)
{
	printf("%sError on %s\ntest case %d\ninput:%s\nexpected:%s\nresult:%s%s\n\n",
		RED, funcname, testcase, input, exp, res, RESET);
}

void	print_parse_rules(const char *func, const char *input, const char *exp, t_parse_rules *t, int testcase)
{
	printf("%sError on %s\ntest case %d\ninput:%s\nexpected:%s\nresult:\n \
		0=%d, #=%d, -=%d, .=%d, +=%d, type=%c, w=%d, \' \'=%d, e=%d, %%=%d%s\n\n",
		RED, func, testcase, input, exp,
		t->fill_zero, t->hash, t->left_side, t->precision, t->sign, t->type, t->width, t->whitespace, t->error, t->percent, RESET);
}

void	print_test(const char *funcname, int correct, int total)
{
	const char	*color = RED;

	if (correct == total)
		color = GREEN;
	printf("%s%-40s %3d / %-3d%s\n", color, funcname, correct, total, RESET);
}

int	get_tval(t_parse_rules *t, int state)
{
	if (state == '0')
		return (t->fill_zero);
	else if (state == '#')
		return (t->hash);
	else if (state == '-')
		return (t->left_side);
	else if (state == '.')
		return (t->precision);
	else if (state == '+')
		return (t->sign);
	else if (state == 'c' || state == 's' || state == 'p' || state == 'd'
		|| state == 'i' || state == 'u' || state == 'x' || state == 'X')
		return (t->type);
	else if (state == 'w')
		return (t->width);
	else if (state == ' ')
		return (t->whitespace);
	else if (state == 'e')
		return (t->error);
	else if (state == '%')
		return (t->percent);
	else
		return 0;
}

int	rule_is_set(t_parse_rules *t, char rule)
{
	if (rule && in_set(rule, "cspdiuxX"))
		return (t->type == rule);
	return (get_tval(t, rule) > 0);
}

int	parse_rule_checker(t_parse_rules *t, char *positivs)
{
	char all_rules[] = "0#-.+w ecspdiuxX%";
	for (int i = 0; all_rules[i]; i++)
	{
		int exp = (in_set(all_rules[i], positivs) != 0);
		if (exp != rule_is_set(t, all_rules[i]))
			return (0);
	}
	return (1);
}

/* Vergleicht eine abgefangene ft_printf-Ausgabe mit der Erwartung von snprintf.
   Prueft Laenge, Inhalt (memcmp, damit auch '\0' zaehlt) und Rueckgabewert.
   Rueckgabe: 1 wenn alles stimmt, sonst 0 (und Fehlerdetails werden ausgegeben). */
int	check_output(const char *func, const char *input, const char *exp,
		int exp_ret, const char *got, int got_len, int got_ret, int testcase)
{
	char	exp_str[64];
	char	got_str[64];

	if (got_len == exp_ret && got_ret == exp_ret
		&& memcmp(got, exp, exp_ret) == 0)
		return (1);
	snprintf(exp_str, sizeof(exp_str), "|%s| (ret %d)", exp, exp_ret);
	snprintf(got_str, sizeof(got_str), "|%s| (ret %d)", got, got_ret);
	print_details(func, input, exp_str, got_str, testcase);
	return (0);
}
