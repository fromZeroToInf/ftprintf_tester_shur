#include "../../tester.h"

/* Bonus: %c mit Flags, Breite und Praezision gegen snprintf */
int	main(void)
{
	const char	*fmt[] = {"%3c", "%-3c", "%1c", "%-1c"};
	int			val[] = {'a', '0', ' ', '\0', 127, 200};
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

			snprintf(input, sizeof(input), "\"%s\", byte %d", fmt[i], val[j]);
			start_capture();
			got_ret = ft_printf(fmt[i], val[j]);
			got_len = stop_capture(got, sizeof(got));
			count += check_output("bonus %c", input, exp, exp_ret,
					got, got_len, got_ret, tc++);
		}
	}
	print_test("bonus %c", count, total);
	return (0);
}
