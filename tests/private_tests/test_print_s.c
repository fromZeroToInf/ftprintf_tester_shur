#include "../../tester.h"
#include <string.h>

int	main(void)
{
	char		long_str[301];
	char		*input[8];
	const char	*exp[8];
	const char	*label[8];
	int			count = 0;
	int			total;
	char		buf[512];

	memset(long_str, 'x', 300);
	long_str[300] = '\0';
	input[0] = "hello";             exp[0] = "hello";    label[0] = "\"hello\"";
	input[1] = "";                  exp[1] = "";         label[1] = "\"\" (leer)";
	input[2] = "a";                 exp[2] = "a";        label[2] = "\"a\"";
	input[3] = "a b\tc\n";          exp[3] = "a b\tc\n"; label[3] = "\"a b\\tc\\n\"";
	input[4] = "\xff\x80";          exp[4] = "\xff\x80"; label[4] = "Bytes 255, 128";
	input[5] = "%d %s";             exp[5] = "%d %s";    label[5] = "\"%d %s\" (kein Format!)";
	input[6] = long_str;            exp[6] = long_str;   label[6] = "300 x 'x'";
	input[7] = NULL;                exp[7] = "(null)";   label[7] = "NULL";
	total = ARRAY_LEN(input) * 2;
	for (int i = 0; i < ARRAY_LEN(input); i++)
	{
		int		exp_len = (int)strlen(exp[i]);
		int		chrs;
		int		len;
		char	*s1;
		char	*s2;

		start_capture();
		chrs = print_s(input[i]);
		len = stop_capture(buf, sizeof(buf));
		if (len == exp_len && memcmp(buf, exp[i], len) == 0)
			count++;
		else
			print_details("print_s: output", label[i], exp[i], buf, i);
		if (chrs == exp_len)
			count++;
		else
		{
			s1 = ft_itoa(exp_len);
			s2 = ft_itoa(chrs);
			print_details("print_s: return value", label[i], s1, s2, i);
			free(s1);
			free(s2);
		}
	}
	print_test("print_s", count, total);
	return (0);
}
