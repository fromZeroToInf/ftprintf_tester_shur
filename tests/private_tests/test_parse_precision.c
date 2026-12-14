#include "../../tester.h"

int	main(void)
{
	const char	*fmt[] = {".001d", ".100d", ".d", "d"};
	int			exp[] = {1, 100, 0, -1};
	int			exp_idx[] = {4, 4, 1, 0};
	int			count = 0;
	int			total = ARRAY_LEN(fmt) * 2;
	const char	*func = "parse_precision";

	for (int i = 0; i < ARRAY_LEN(fmt); i++)
	{
		t_parse_rules	*t = create_t_parse_rules();
		const char		*exp_ptr = &fmt[i][exp_idx[i]];
		const char		*ptr = parse_precision(fmt[i], t);
		int				p_num = get_tval(t, '.');
		int				res;
		char			*s1;
		char			*s2;

		res = assert_int(exp[i], p_num);
		if (!res)
		{
			s1 = ft_itoa(exp[i]);
			s2 = ft_itoa(p_num);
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
