#include "../../tester.h"

int	main(void)
{
	const char	*fmt[] = {
		"% +d",
		"%-010d",
		"%010.10d",
		"% d",
		"% i",
		"% x",
		"%.10p",
		"%#x",
		"%#d",
		"%+c",
		"%010x",
		"%010p",
		"%%a",
	};
	char		*exp_state[] = {
		"+d",
		"-wd",
		".wd",
		" d",
		" i",
		"x",
		"p",
		"#x",
		"d",
		"c",
		"0wx",
		"wp",
		"%",
	};

	int	count = 0;
	int	total = ARRAY_LEN(fmt);
	char	*func = "parse_rule_cleaner";

	for (int i = 0; i < total; i++)
	{
		t_parse_rules	*t = create_t_parse_rules();
		read_fmt(fmt[i], t);
		parse_rule_cleaner(t);
		int			entries = parse_rule_checker(t, exp_state[i]);
		if (!entries)
			print_parse_rules(func, fmt[i], exp_state[i], t, i);
		else
			count++;
		free(t);
	}
	print_test(func, count, total);
	return (0);
}
