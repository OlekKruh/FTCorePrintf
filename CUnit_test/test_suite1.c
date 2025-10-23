/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_siute1.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: okruhlia <okruhlia@student.42warsaw.pl>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/19 16:20:19 by okruhlia          #+#    #+#             */
/*   Updated: 2025/10/20 22:12:57 by okruhlia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <CUnit/CUnit.h>
#include <limits.h>
#include <string.h>
#include "../ft_printf.h"

void	output_char_extended(void)
{
	int implement, origin;

	// Базовые + управляющие символы
	char tests[] = {'A', ' ', '\n', '\t', 127, '\0'};
	for (size_t i = 0; i < sizeof(tests); i++)
	{
		implement = ft_printf("Char test: [%c]\n", tests[i]);
		origin = printf("Char test: [%c]\n", tests[i]);
		CU_ASSERT_EQUAL(implement, origin);
	}

	// Несколько подряд
	implement = ft_printf("Chars: %c %c %c %c\n", 'A', 'B', 'C', 'D');
	origin = printf("Chars: %c %c %c %c\n", 'A', 'B', 'C', 'D');
	CU_ASSERT_EQUAL(implement, origin);
}

void	output_str_extended(void)
{
	int implement, origin;
	char long_str[1024];
	memset(long_str, 'A', 1023);
	long_str[1023] = '\0';

	// Очень длинная строка
	implement = ft_printf("Long string: %s\n", long_str);
	origin = printf("Long string: %s\n", long_str);
	CU_ASSERT_EQUAL(implement, origin);

	// Строка с управляющими символами
	char ctrl_str[] = "Line1\nLine2\tEnd";
	implement = ft_printf("Ctrl: %s\n", ctrl_str);
	origin = printf("Ctrl: %s\n", ctrl_str);
	CU_ASSERT_EQUAL(implement, origin);

	// NULL
	implement = ft_printf("Null: %s\n", NULL);
	origin = printf("Null: %s\n", NULL);
	CU_ASSERT_EQUAL(implement, origin);
}

void	output_hex_extended(void)
{
	unsigned int tests[] = {0, 1, 10, 255, 4095, 0xABCDEF, 0xdeadbeef, UINT_MAX, 0x80000000};
	for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); i++)
	{
		int implement = ft_printf("x: %x | X: %X\n", tests[i], tests[i]);
		int origin = printf("x: %x | X: %X\n", tests[i], tests[i]);
		CU_ASSERT_EQUAL(implement, origin);
	}
}

void	output_pointer_extended(void)
{
	void *ptrs[] = {
			NULL,
			(void *)0x1,
			(void *)0x7FFFFFFFFFFF,
			(void *)0xDEADBEEF,
			(void *)&ptrs
	};

	for (size_t i = 0; i < sizeof(ptrs)/sizeof(ptrs[0]); i++)
	{
		int implement = ft_printf("Ptr: %p\n", ptrs[i]);
		int origin = printf("Ptr: %p\n", ptrs[i]);
		CU_ASSERT_EQUAL(implement, origin);
	}
}

void	output_combined(void)
{
	int implement, origin;
	char *str = "test";
	void *ptr = str;

	// Все типы в одной строке
	implement = ft_printf("Mix: %c %s %d %u %x %p %%\n", 'A', str, -42, 42, 255, ptr);
	origin = printf("Mix: %c %s %d %u %x %p %%\n", 'A', str, -42, 42, 255, ptr);
	CU_ASSERT_EQUAL(implement, origin);

	// Несколько подряд без пробелов
	implement = ft_printf("Tight: %c%s%d%x%p%%\n", 'B', "CD", 123, 0x42, ptr);
	origin = printf("Tight: %c%s%d%x%p%%\n", 'B', "CD", 123, 0x42, ptr);
	CU_ASSERT_EQUAL(implement, origin);
}

void	suite1(void)
{
	CU_pSuite suite = CU_add_suite("EdgeCases", 0, 0);
	CU_add_test(suite, "chars extended\n", output_char_extended);
	CU_add_test(suite, "strings extended\n", output_str_extended);
	CU_add_test(suite, "hex extended\n", output_hex_extended);
	CU_add_test(suite, "pointer extended\n", output_pointer_extended);
	CU_add_test(suite, "combined formats\n", output_combined);
}

