#include "../../tester.h"

/*
 * parse_percent erwartet den Pointer auf dem einleitenden '%'.
 * Es ueberspringt dieses '%'. Folgt ein zweites '%' (also "%%"),
 * wird percent = 1 gesetzt und auch das zweite '%' uebersprungen.
 * Ohne einleitendes '%' bleibt der Pointer unveraendert.
 */
int	main(void)
{
	const char	*input[] = {"%%", "%e", "%-5d", "a"};
	int			exp_pct[] = {1, 0, 0, 0};
	int			exp_idx[] = {2, 1, 1, 0};
	int			count = 0;
	int			total = ARRAY_LEN(input) * 2;
	const char	*func = "parse_percent";

	for (int i = 0; i < ARRAY_LEN(input); i++)
	{
		t_parse_rules	*t = create_t_parse_rules();
		const char		*exp_ptr = &input[i][exp_idx[i]];
		const char		*pos = parse_percent(input[i], t);
		int				res;
		char			*s1;
		char			*s2;

		res = assert_int(exp_pct[i], t->percent);
		if (!res)
		{
			s1 = ft_itoa(exp_pct[i]);
			s2 = ft_itoa(t->percent);
			print_details(func, input[i], s1, s2, i);
			free(s1);
			free(s2);
		}
		count += res;
		res = assert_ulong((void *)exp_ptr, (void *)pos);
		if (!res)
			print_details("parse_percent: pointer check", input[i], exp_ptr, pos, i);
		count += res;
		free(t);
	}
	print_test(func, count, total);
	return (0);
}
