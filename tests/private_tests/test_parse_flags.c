#include "../../tester.h"

int main(void)
{
	const char	*fmt[] = {"%##a", "%++a", "%--a", "%  a", "%00a"};
	int			exp_state[] = {'#', '+', '-', ' ', '0'};
	int			count = 0;
	int			total = ARRAY_LEN(fmt) * 2;
	const char	*func = "parse_flags";

	for (int i = 0; i < ARRAY_LEN(fmt); i++)
	{
		t_parse_rules	*t = create_t_parse_rules();
		const char		*exp_ptr = &fmt[i][3];
		const char		*ptr_pos = parse_flags(&fmt[i][1], t);
		int				t_val = get_tval(t, exp_state[i]);
		int				res;
		char			*str;

		res = assert_ulong((void *)exp_ptr, (void *)ptr_pos);
		if (!res)
			print_details(func, fmt[i], exp_ptr, ptr_pos, i);
		count += res;
		res = assert_int(1, t_val);
		if (!res)
		{
			str = ft_itoa(t_val);
			print_details(func, fmt[i], "1", str, i);
			free(str);
		}
		count += res;
		free(t);
	}
	print_test(func, count, total);
	return (0);
}
