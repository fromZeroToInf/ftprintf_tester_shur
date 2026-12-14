#include "../../tester.h"

static int	run_cases(const char *func, int (*fn)(int), const int *input, int n)
{
	int		count = 0;
	char	exp[32];
	char	buf[64];

	for (int i = 0; i < n; i++)
	{
		int		exp_len = snprintf(exp, sizeof(exp), "%d", input[i]);
		int		chrs;
		int		len;
		char	*s1;
		char	*s2;

		start_capture();
		chrs = fn(input[i]);
		len = stop_capture(buf, sizeof(buf));
		if (len == exp_len && memcmp(buf, exp, len) == 0)
			count++;
		else
			print_details(func, exp, exp, buf, i);
		if (chrs == exp_len)
			count++;
		else
		{
			s1 = ft_itoa(exp_len);
			s2 = ft_itoa(chrs);
			print_details(func, exp, s1, s2, i);
			free(s1);
			free(s2);
		}
	}
	return (count);
}

int	main(void)
{
	int	input[] = {0, 1, -1, 9, 10, -10, 42, -42, 1000000,
		INT_MAX, INT_MIN, INT_MIN + 1};
	int	n = ARRAY_LEN(input);

	print_test("print_d", run_cases("print_d", print_d, input, n), n * 2);
	print_test("print_i", run_cases("print_i", print_i, input, n), n * 2);
	return (0);
}
