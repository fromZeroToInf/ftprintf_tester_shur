#include "../../tester.h"

static int	check_ptr(const char *in, const char *exp, const char *res, int i)
{
	if (assert_ulong((void *)exp, (void *)res))
		return (1);
	print_details("read_fmt: pointer check", in, exp, res, i);
	return (0);
}

static int	check_val(const char *in, int exp, int res, int i)
{
	char	*s1;
	char	*s2;

	if (assert_int(exp, res))
		return (1);
	s1 = ft_itoa(exp);
	s2 = ft_itoa(res);
	print_details("read_fmt", in, s1, s2, i);
	free(s1);
	free(s2);
	return (0);
}

int	main(void)
{
	const char		*big = "%+-# 010.010da";
	int				big_states[] = {'+', '-', '#', ' ', '0', 'w', '.', 'd'};
	int				big_exp[] = {1, 1, 1, 1, 1, 10, 10, 'd'};
	int				count = 0;
	int				total = 0;
	int				tc = 0;
	t_parse_rules	*t;
	const char		*ptr;

	{
		const char	*s = "%%a";

		t = create_t_parse_rules();
		ptr = read_fmt(s, t);
		count += check_val(s, 1, t->percent, tc++);
		count += check_val(s, 0, t->error, tc++);
		count += check_ptr(s, &s[2], ptr, tc++);
		total += 3;
		free(t);
	}
	t = create_t_parse_rules();
	ptr = read_fmt(big, t);
	for (int i = 0; i < ARRAY_LEN(big_states); i++)
	{
		count += check_val(big, big_exp[i], get_tval(t, big_states[i]), tc++);
		total += 1;
	}
	count += check_ptr(big, &big[13], ptr, tc++);
	total += 1;
	free(t);
	{
		const char	*s = "%y%d";

		t = create_t_parse_rules();
		ptr = read_fmt(s, t);
		count += check_val(s, 1, t->error, tc++);
		count += check_ptr(s, &s[2], ptr, tc++);
		total += 2;
		free(t);
	}
	{
		const char	*s = "%";

		t = create_t_parse_rules();
		ptr = read_fmt(s, t);
		count += check_ptr(s, &s[1], ptr, tc++);
		total += 1;
		free(t);
	}
	print_test("read_fmt", count, total);
	return (0);
}
