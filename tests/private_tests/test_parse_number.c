#include "../../tester.h"

int	main(void)
{
	const char	*fmt[] = {"01.", "100d"};
	int			state[] = {'w', '.'};
	int			exp[] = {1, 100};
	int			exp_idx[] = {2, 3};
	int			count = 0;
	int			total = ARRAY_LEN(fmt) * 2;
	const char	*func = "parse_number";

	for (int i = 0; i < ARRAY_LEN(fmt); i++)
	{
		t_parse_rules	*t = create_t_parse_rules();
		const char		*exp_ptr = &fmt[i][exp_idx[i]];
		const char		*ptr = parse_number(fmt[i], t, state[i]);
		int				tval = get_tval(t, state[i]);
		int				res;
		char			*s1;
		char			*s2;

		res = assert_int(exp[i], tval);
		if (!res)
		{
			s1 = ft_itoa(exp[i]);
			s2 = ft_itoa(tval);
			print_details(func, fmt[i], s1, s2, i);
			free(s1);
			free(s2);
		}
		count += res;
		res = assert_ulong((void *)exp_ptr, (void *)ptr);
		if (!res)
			print_details(func, fmt[i], exp_ptr, ptr, i);
		count += res;
		free(t);
	}
	print_test(func, count, total);
	return (0);
}
