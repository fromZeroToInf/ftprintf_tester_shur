#include "../../tester.h"

/* Bonus: %s mit Flags, Breite und Praezision gegen snprintf */
int	main(void)
{
	const char	*fmt[] = {"%10s", "%-10s", "%.0s", "%.2s", "%7.3s", "%-7.3s", "%.10s",
		"%1s", "%.6s", "%.7s"};
	char		*val[] = {"", "a", "hello", "hello world", NULL};
	const char	*label[] = {"\"\"", "\"a\"", "\"hello\"", "\"hello world\"",
		"NULL"};
	int			count = 0;
	int			total = ARRAY_LEN(fmt) * ARRAY_LEN(val);
	int			tc = 0;
	char		exp[256];
	char		got[256];
	char		input[64];

	for (int i = 0; i < ARRAY_LEN(fmt); i++)
	{
		for (int j = 0; j < ARRAY_LEN(val); j++)
		{
			int	exp_ret = snprintf(exp, sizeof(exp), fmt[i], val[j]);
			int	got_ret;
			int	got_len;

			snprintf(input, sizeof(input), "\"%s\", %s", fmt[i], label[j]);
			start_capture();
			got_ret = ft_printf(fmt[i], val[j]);
			got_len = stop_capture(got, sizeof(got));
			count += check_output("bonus %s", input, exp, exp_ret,
					got, got_len, got_ret, tc++);
		}
	}
	print_test("bonus %s", count, total);
	return (0);
}
