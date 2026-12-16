#include "../../tester.h"

/*
 * Gemischte Format-Strings mit mehreren Argumenten, %%, normaler Text.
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
		count += check_output("ft_printf mixed", #__VA_ARGS__, exp, \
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
	char	*null_str = NULL;

	CHECK("%s", "");
	CHECK("abc");
	CHECK("%%");
	CHECK("%%%%");
	CHECK("100%%");
	CHECK("hello %s, %c%c! %d%% %i %u", "world", 'o', 'k', 42, -7, 3000000000u);
	CHECK("%x %X %p %p", 255, 255, (void *)0xdead, (void *)0);
	CHECK("%d %s %c %u %x %X %p %%", -5, "str", 'c', 7u, 0xabu, 0xABu,
		(void *)0x10);
	CHECK("a%%b%d%s%c%x%p", 1, "z", 'q', 255, (void *)16);
	CHECK("%d %d", INT_MIN, INT_MAX);
	CHECK("%s %s", null_str, "ok");
	CHECK("%c%c%c", 'a', '\0', 'b');
	print_test("ft_printf mixed", count, total);
	return (0);
}
