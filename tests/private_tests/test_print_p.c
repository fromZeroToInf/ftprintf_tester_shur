#include "../../tester.h"

int	main(void)
{
	void		*input[] = {(void *)0x1, (void *)0xff, (void *)0x1234,
		(void *)0xdeadbeef, (void *)ULONG_MAX, NULL};
	const char	*exp[] = {"0x1", "0xff", "0x1234",
		"0xdeadbeef", "0xffffffffffffffff", "(nil)"};
	int		count = 0;
	int		total = ARRAY_LEN(input);
	char		buf[256];
	char		*func = "print_p";

	for (int i = 0; i < total; i++)
	{
		start_capture();
		print_p(input[i], 0);
		stop_capture(buf, sizeof(buf));
		if (memcmp(exp[i], buf, strlen(buf) + 1) == 0)
			count += 1;
		else
		{
			print_details("print_p: conversion", (char *) input[i], exp[i], buf, i);
		}
	}
	print_test(func, count, total);
	return (0);
}
