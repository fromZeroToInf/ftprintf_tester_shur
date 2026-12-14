#include "../../tester.h"

/* Gibt ein Byte lesbar aus: druckbar als 'x', sonst als Zahl. */
static void	byte_to_str(unsigned char c, char *out, size_t size)
{
	if (c >= 32 && c < 127)
		snprintf(out, size, "'%c'", c);
	else
		snprintf(out, size, "byte %d", c);
}

int	main(void)
{
	unsigned char	input[] = {'a', ' ', '\n', '\0', 127, 200, 255};
	int				count = 0;
	int				total = ARRAY_LEN(input) * 2;
	char			buf[16];
	char			in_str[16];
	char			res_str[16];

	for (int i = 0; i < ARRAY_LEN(input); i++)
	{
		int		chrs;
		int		len;
		char	*s;

		byte_to_str(input[i], in_str, sizeof(in_str));
		start_capture();
		chrs = print_c(input[i]);
		len = stop_capture(buf, sizeof(buf));
		/* 1. Ausgabe: genau ein Byte mit genau diesem Wert */
		if (len == 1 && (unsigned char)buf[0] == input[i])
			count++;
		else
		{
			if (len == 1)
				byte_to_str((unsigned char)buf[0], res_str, sizeof(res_str));
			else
				snprintf(res_str, sizeof(res_str), "%d bytes", len);
			print_details("print_c: output", in_str, in_str, res_str, i);
		}
		if (chrs == 1)
			count++;
		else
		{
			s = ft_itoa(chrs);
			print_details("print_c: return value", in_str, "1", s, i);
			free(s);
		}
	}
	print_test("print_c", count, total);
	return (0);
}
