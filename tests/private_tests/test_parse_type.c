#include "../../tester.h"

int	main(void)
{
	const char	*fmt[] = {"a", "c", "X", ""};
	int			exp_tval[] = {1, 'c', 'X', 1};
	int			exp_state[] = {'e', 'c', 'X', 'e'};
	int			exp_idx[] = {1, 1, 1, 0};
	int			count = 0;
	int			total = ARRAY_LEN(fmt) * 2;
	const char	*func = "parse_type";

	for (int i = 0; i < ARRAY_LEN(fmt); i++)
	{
		t_parse_rules	*t = create_t_parse_rules();
		const char		*exp_ptr = &fmt[i][exp_idx[i]];
		const char		*ptr = parse_type(fmt[i], t);
		int				tval = get_tval(t, exp_state[i]);
		int				res;
		char			*s1;
		char			*s2;

		res = assert_int(exp_tval[i], tval);
		if (!res)
		{
			s1 = ft_itoa(exp_tval[i]);
			s2 = ft_itoa(tval);
			print_details(func, fmt[i], s1, s2, i);
			free(s1);
			free(s2);
		}
		count += res;
		res = assert_ulong((void *)exp_ptr, (void *)ptr);
		if (!res)
			print_details("parse_type: pointer check", fmt[i], exp_ptr, ptr, i);
		count += res;
		free(t);
	}
	print_test(func, count, total);
	return (0);
}
