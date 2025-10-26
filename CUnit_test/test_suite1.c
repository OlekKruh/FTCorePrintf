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

#include <CUnit/CUnit.h>
#include "../ft_printf.h"

void	output_simpl_string(void)
{
	int	implement;
	int origin;
	implement = ft_printf("Hello, world!\n");
	origin = printf("Hello, world!\n");
	CU_ASSERT_EQUAL(origin, implement);

	implement = ft_printf("Ababagalamaga\n");
	origin = printf("Ababagalamaga\n");
	CU_ASSERT_EQUAL(origin, implement);

	implement = ft_printf("I know Kung Fu!\n");
	origin = printf("I know Kung Fu!\n");
	CU_ASSERT_EQUAL(origin, implement);
}

void	output_char(void)
{
	int		implement;
	int		origin;
	char	c;

	c = 'W';
	implement = ft_printf("Hello, %corld!\n", c);
	origin = printf("Hello, %corld!\n", c);
	CU_ASSERT_EQUAL(origin, implement);

	c = 'A';
	implement = ft_printf("%cbabagalamaga\n", c);
	origin = printf("%cbabagalamaga\n", c);
	CU_ASSERT_EQUAL(origin, implement);

	c = 'F';
	implement = ft_printf("I know Kung %cu!\n", c);
	origin = printf("I know Kung %cu!\n", c);
	CU_ASSERT_EQUAL(origin, implement);

	c = '\0';
	implement = ft_printf("No char -> %c!\n", c);
	origin = printf("No char -> %c!\n", c);
	CU_ASSERT_EQUAL(origin, implement);
}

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

void	output_str(void)
{
	int		implement;
	int		origin;
	char	*s;

	s = "World!";
	implement = ft_printf("Hello, %s\n", s);
	origin = printf("Hello, %s\n", s);
	CU_ASSERT_EQUAL(origin, implement);

	s = "Ababagalamaga";
	implement = ft_printf("%s\n", s);
	origin = printf("%s\n", s);
	CU_ASSERT_EQUAL(origin, implement);

	s = "Fu";
	implement = ft_printf("I know Kung %s!\n", s);
	origin = printf("I know Kung %s!\n", s);
	CU_ASSERT_EQUAL(origin, implement);

	s = "";
	implement = ft_printf("No string -> %s!\n", s);
	origin = printf("No string -> %s!\n", s);
	CU_ASSERT_EQUAL(origin, implement);

	s = NULL;
	implement = ft_printf("NULL -> %s!\n", s);
	origin = printf("NULL -> %s!\n", s);
	CU_ASSERT_EQUAL(origin, implement);
}

void	output_str_extended(void)
{
	int implement, origin;
	char long_str[1024];
	memset(long_str, 'A', 1023);
	long_str[1023] = '\0';

	implement = ft_printf("Long string: %s\n", long_str);
	origin = printf("Long string: %s\n", long_str);
	CU_ASSERT_EQUAL(implement, origin);

	char ctrl_str[] = "Line1\nLine2\tEnd";
	implement = ft_printf("Ctrl: %s\n", ctrl_str);
	origin = printf("Ctrl: %s\n", ctrl_str);
	CU_ASSERT_EQUAL(implement, origin);

	implement = ft_printf("Null: %s\n", NULL);
	origin = printf("Null: %s\n", NULL);
	CU_ASSERT_EQUAL(implement, origin);
}

void	output_fig(void)
{
	int implement;
	int origin;

	implement = ft_printf("Value d: %d\n", 42);
	origin = printf("Value d: %d\n", 42);
	CU_ASSERT_EQUAL(implement, origin);

	implement = ft_printf("Value i: %i\n", -42);
	origin = printf("Value i: %i\n", -42);
	CU_ASSERT_EQUAL(implement, origin);

	implement = ft_printf("Zero d: %d\n", 0);
	origin = printf("Zero d: %d\n", 0);
	CU_ASSERT_EQUAL(implement, origin);

	implement = ft_printf("Big i: %i\n", INT_MAX);
	origin = printf("Big i: %i\n", INT_MAX);
	CU_ASSERT_EQUAL(implement, origin);

	implement = ft_printf("Negative big d: %d\n", INT_MIN);
	origin = printf("Negative big d: %d\n", INT_MIN);
	CU_ASSERT_EQUAL(implement, origin);
}

void	output_hex(void)
{
	struct {
		const char *format;
		unsigned int value;
	} tests[] = {
			// Lowercase %x tests
			{"Value x: %x\n", 42},
			{"Zero x: %x\n", 0},
			{"Big x: %x\n", UINT_MAX},
			{"Mid x: %x\n", 0x7FFFFFFF},

			// Uppercase %X tests
			{"Value X: %X\n", 42},
			{"Zero X: %X\n", 0},
			{"Big X: %X\n", UINT_MAX},
			{"Mid X: %X\n", 0x7FFFFFFF}
	};

	for (size_t i = 0; i < sizeof(tests)/sizeof(tests[0]); ++i)
	{
		int implement = ft_printf(tests[i].format, tests[i].value);
		int origin = printf(tests[i].format, tests[i].value);
		CU_ASSERT_EQUAL(implement, origin);
	}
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

void	output_pointer(void)
{
	int a = 42;
	void *ptr_null = NULL;
	void *ptr_a = &a;
	void *ptr_arbitrary = (void *)0xDEADBEEF;

	int implement;
	int origin;

	implement = ft_printf("Null ptr: %p\n", ptr_null);
	origin = printf("Null ptr: %p\n", ptr_null);
	CU_ASSERT_EQUAL(implement, origin);

	implement = ft_printf("Pointer to a: %p\n", ptr_a);
	origin = printf("Pointer to a: %p\n", ptr_a);
	CU_ASSERT_EQUAL(implement, origin);

	implement = ft_printf("Arbitrary ptr: %p\n", ptr_arbitrary);
	origin = printf("Arbitrary ptr: %p\n", ptr_arbitrary);
	CU_ASSERT_EQUAL(implement, origin);
}

void	output_pointer_extended(void)
{
	void *ptrs[] = {
			NULL,
			(void *)0,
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

void	output_unsigned(void)
{
	int implement;
	int origin;

	// Обычное число
	implement = ft_printf("Unsigned u: %u\n", 42);
	origin = printf("Unsigned u: %u\n", 42);
	CU_ASSERT_EQUAL(implement, origin);

	// Ноль
	implement = ft_printf("Zero u: %u\n", 0);
	origin = printf("Zero u: %u\n", 0);
	CU_ASSERT_EQUAL(implement, origin);

	// Максимальное значение unsigned int
	implement = ft_printf("Max u: %u\n", UINT_MAX);
	origin = printf("Max u: %u\n", UINT_MAX);
	CU_ASSERT_EQUAL(implement, origin);

	// Среднее значение
	implement = ft_printf("Middle u: %u\n", 42949672);
	origin = printf("Middle u: %u\n", 42949672);
	CU_ASSERT_EQUAL(implement, origin);

	// Текст вокруг
	implement = ft_printf("Prefix %u Suffix\n", 12345);
	origin = printf("Prefix %u Suffix\n", 12345);
	CU_ASSERT_EQUAL(implement, origin);

	// Несколько подряд
	implement = ft_printf("Multi u: %u %u %u\n", 1, 22, 333);
	origin = printf("Multi u: %u %u %u\n", 1, 22, 333);
	CU_ASSERT_EQUAL(implement, origin);

	// -----------------------------
	// Нестандартные случаи (отрицательные значения)
	// -----------------------------

	// Отрицательное число
	implement = ft_printf("Negative u: %u\n", -1);
	origin = printf("Negative u: %u\n", -1);
	CU_ASSERT_EQUAL(implement, origin);

	// Ещё одно отрицательное число
	implement = ft_printf("Negative u: %u\n", -42);
	origin = printf("Negative u: %u\n", -42);
	CU_ASSERT_EQUAL(implement, origin);

	// INT_MIN как unsigned
	implement = ft_printf("INT_MIN as u: %u\n", INT_MIN);
	origin = printf("INT_MIN as u: %u\n", INT_MIN);
	CU_ASSERT_EQUAL(implement, origin);

	// INT_MAX как unsigned
	implement = ft_printf("INT_MAX as u: %u\n", INT_MAX);
	origin = printf("INT_MAX as u: %u\n", INT_MAX);
	CU_ASSERT_EQUAL(implement, origin);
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
	CU_add_test(suite, "simpl string\n", output_simpl_string);
	CU_add_test(suite, "char\n", output_char);
	CU_add_test(suite, "chars extended\n", output_char_extended);
	CU_add_test(suite, "string\n",output_str);
	CU_add_test(suite, "strings extended\n", output_str_extended);
	CU_add_test(suite, "output fig\n", output_fig);
	CU_add_test(suite, "hex\n", output_hex);
	CU_add_test(suite, "hex extended\n", output_hex_extended);
	CU_add_test(suite, "pointer\n", output_pointer);
	CU_add_test(suite, "pointer extended\n", output_pointer_extended);
	CU_add_test(suite, "unsigned\n", output_unsigned);
	CU_add_test(suite, "combined formats\n", output_combined);
}

