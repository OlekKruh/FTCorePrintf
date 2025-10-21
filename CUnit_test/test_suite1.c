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
#include "../printf_lib.h"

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

void	suite1(void)
{
	CU_pSuite suite = CU_add_suite("Suite1", 0, 0);
	CU_add_test(suite, "simpl string\n", output_simpl_string);
	CU_add_test(suite, "input char\n", output_char);
	CU_add_test(suite, "add string\n",output_str);
	CU_add_test(suite, "output fig\n", output_fig);
	CU_add_test(suite, "output_hex\n", output_hex);
	CU_add_test(suite, "output_pointer\n", output_pointer);
}
