#include "../../tester.h"

int	main(void)
{
	unsigned int	input[] = {0, 255, UINT_MAX};
	char			*exp[] = {"0", "255", "4294967295"};
	int			count = 0;
	int			total = ARRAY_LEN(input);
	char			buf[256];
	char			*func = "print_u";

	for (int i = 0; i < total; i++)
	{
		start_capture();
		print_u(input[i]);
		stop_capture(buf, sizeof(buf));
		if (memcmp(exp[i], buf, strlen(buf) + 1) == 0)
			count += 1;
		else
		{
			char	*num = ft_itoa(input[i]);
			print_details("print_u: conversion", num, exp[i], buf, i);
			free(num);
		}
	}
	print_test(func, count, total);
	return (0);
}
