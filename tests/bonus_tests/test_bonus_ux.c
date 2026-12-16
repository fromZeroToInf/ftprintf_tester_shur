#include "../../tester.h"

/* Bonus: %u %x %X mit Flags, Breite und Praezision gegen snprintf */
int	main(void)
{
	const char	*fmt[] = {"%#x", "%#X", "%5u", "%-5x", "%05X", "%.4x", "%#.4x", "%#8x",
		"%#-8x", "%#08x", "%.0x", "%#.0x", "%5.0u", "%-10.6u",
		"%010u", "%.0u", "%-3X"};
	unsigned int	val[] = {0, 1, 15, 16, 255, 4096, 0xdeadbeef, UINT_MAX};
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

			snprintf(input, sizeof(input), "\"%s\", %u", fmt[i], val[j]);
			start_capture();
			got_ret = ft_printf(fmt[i], val[j]);
			got_len = stop_capture(got, sizeof(got));
			count += check_output("bonus %u %x %X", input, exp, exp_ret,
					got, got_len, got_ret, tc++);
		}
	}
	print_test("bonus %u %x %X", count, total);
	return (0);
}
