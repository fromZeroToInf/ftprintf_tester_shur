#include "../../tester.h"

int	main(void)
{
	unsigned long	input[] = {0, 15, 16, 255, 255, 0xdeadbeef, UINT_MAX, ULONG_MAX};
	int				large[] = {1, 1 , 1, 1, 1, 1, 1, 1};
	const char		*exp[] = {"0", "F", "10", "FF", "FF", "DEADBEEF",
		"FFFFFFFF", "FFFFFFFFFFFFFFFF"};
	int				count = 0;
	int				total = ARRAY_LEN(input) * 2;
	const char		*func = "print_X";
	char			buf[256];
	char			in_str[32];

	for (int i = 0; i < ARRAY_LEN(input); i++)
	{
		int		exp_len = (int)strlen(exp[i]);
		int		chrs;
		int		len;
		char	*s1;
		char	*s2;

		snprintf(in_str, sizeof(in_str), "%lu (large=%d)", input[i], large[i]);
		start_capture();
		chrs = print_x(input[i], large[i]);
		len = stop_capture(buf, sizeof(buf));
		/* 1. Ausgabe: Laenge und Inhalt */
		if (len == exp_len && memcmp(buf, exp[i], len) == 0)
			count++;
		else
			print_details("print_X: output", in_str, exp[i], buf, i);
		/* 2. Rueckgabewert: Anzahl geschriebener Zeichen */
		if (chrs == exp_len)
			count++;
		else
		{
			s1 = ft_itoa(exp_len);
			s2 = ft_itoa(chrs);
			print_details("print_X: return value", in_str, s1, s2, i);
			free(s1);
			free(s2);
		}
	}
	print_test(func, count, total);
	return (0);
}
