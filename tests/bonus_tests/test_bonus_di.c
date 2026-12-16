#include "../../tester.h"

/* Bonus: %d %i mit Flags, Breite und Praezision gegen snprintf */
int	main(void)
{
	const char	*fmt[] = {"%5d", "%-5d", "%05d", "%.3d", "%.0d", "%8.3d", "%-8.3d",
		"%08.3d", "%+d", "% d", "%+5d", "% 5d", "%+05d", "% 05d",
		"%-+6d", "%- 6d", "%+.0d", "% .0d", "%1d", "%.d", "%-1.1d",
		"%012d", "%-012d", "%+i", "% i", "%-5i"};
	int			val[] = {0, 1, -1, 9, 10, 42, -42, INT_MAX, INT_MIN};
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

			snprintf(input, sizeof(input), "\"%s\", %d", fmt[i], val[j]);
			start_capture();
			got_ret = ft_printf(fmt[i], val[j]);
			got_len = stop_capture(got, sizeof(got));
			count += check_output("bonus %d %i", input, exp, exp_ret,
					got, got_len, got_ret, tc++);
		}
	}
	print_test("bonus %d %i", count, total);
	return (0);
}
