#include "../../tester.h"

/* Pflichtteil: %c ohne Flags gegen snprintf */
int	main(void)
{
	const char	*fmt[] = {"%c", "a%cb", "%c%%"};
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
			count += check_output("ft_printf %c", input, exp, exp_ret,
					got, got_len, got_ret, tc++);
		}
	}
	print_test("ft_printf %c", count, total);
	return (0);
}
