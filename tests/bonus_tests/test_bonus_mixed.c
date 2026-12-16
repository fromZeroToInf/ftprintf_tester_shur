#include "../../tester.h"

/*
 * Bonus: gemischte Format-Strings mit Flags mit mehreren Argumenten, %%, normaler Text.
 * Jeder Fall steht einzeln, weil die Argumentlisten verschieden sind.
 * CHECK ruft snprintf und ft_printf mit denselben Argumenten auf.
 */
#define CHECK(...) \
	do { \
		int	exp_ret = snprintf(exp, sizeof(exp), __VA_ARGS__); \
		int	got_ret; \
		int	got_len; \
		start_capture(); \
		got_ret = ft_printf(__VA_ARGS__); \
		got_len = stop_capture(got, sizeof(got)); \
		count += check_output("bonus mixed", #__VA_ARGS__, exp, \
				exp_ret, got, got_len, got_ret, tc++); \
		total++; \
	} while (0)

int	main(void)
{
	int		count = 0;
	int		total = 0;
	int		tc = 0;
	char	exp[512];
	char	got[512];

	CHECK("|%-8.3d|%08d|% d|%+d|%5.0d|", -7, -42, 42, 0, 0);
	CHECK("|%10s|%-10.3s|%5c|%-3c|", "abc", "abcdef", 'z', 'y');
	CHECK("%#x %#X %#x", 255, 255, 0);
	CHECK("|%-20p|%20p|", (void *)0xdead, (void *)0);
	CHECK("%+d % d %+i % i", 5, 5, -5, -5);
	CHECK("%05u|%-5u|%.3u", 7u, 7u, 7u);
	CHECK("%.0s|%.3s|%-6.2s|", "abc", "abc", "abc");
	print_test("bonus mixed", count, total);
	return (0);
}
