/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fda-cruz <fda-cruz@student.42lisboa.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 11:47:44 by fda-cruz          #+#    #+#             */
/*   Updated: 2025/11/11 14:16:29 by fda-cruz         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	pick_conversion(char conversion, va_list args)
{
	void	*ptr;

	if (conversion == 'c')
		return (ft_putchr(va_arg(args, int)));
	else if (conversion == 's')
		return (ft_putstr(va_arg(args, char *)));
	else if (conversion == 'p')
	{
		ptr = va_arg(args, void *);
		if (!ptr)
			return (write(1, "(nil)", 5));
		return (ft_putptr((unsigned long) ptr));
	}
	else if (conversion == 'd' || conversion == 'i')
		return (ft_putnbr(va_arg(args, int)));
	else if (conversion == 'u')
		return (ft_putunsnbr(va_arg(args, unsigned int)));
	else if (conversion == 'x')
		return (ft_puthexa(va_arg(args, unsigned int), 0));
	else if (conversion == 'X')
		return (ft_puthexa(va_arg(args, unsigned int), 1));
	else
		return (ft_putchr('\045'));
	return (1);
}

int	print(const char *format, va_list args)
{
	int	result;
	int	count;

	count = 0;
	while (*format)
	{
		result = 0;
		if (*format == '\045')
		{
			result = pick_conversion(*(format + 1), args);
			if (result == -1)
				return (-1);
			count += result;
			format++;
		}
		else
		{
			result = ft_putchr(*format);
			if (result == -1)
				return (-1);
			count++;
		}
		format++;
	}
	return (count);
}

int	find_occurrences(char possible_conversion, const char *conversions)
{
	int	c_index;

	if (!possible_conversion)
		return (0);
	c_index = 0;
	while (conversions[c_index])
	{
		if (conversions[c_index] == possible_conversion)
			return (1);
		c_index++;
	}
	return (0);
}

int	validate_input(const char *format)
{
	char	*conversions;
	int		index;

	if (!format)
		return (0);
	conversions = "cspdiuxX\045";
	index = 0;
	while (format[index])
	{
		if (format[index] == '\045')
		{
			if (!find_occurrences(format[index + 1], conversions))
				return (0);
			else
				index++;
		}
		index++;
	}
	return (1);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;

	if (!validate_input(format))
		return (-1);
	va_start(args, format);
	count = print(format, args);
	va_end(args);
	return (count);
}

/*
#include <stdio.h>
#include <limits.h>

int	ft_strlen(char *str)
{
	int	index;
	index = 0;
	while (str[index])
		index++;
	return (index);
}

void	test_characters()
{
	printf("\n");
	
	printf("|--------------------------------------------------------|\n");
	printf("|                     Tests Char %%c                      |\n");
	printf("|--------------------------------------------------------|\n\n");

	char	tc;
	int		tc_v;
	int		count;
	int		index;

	tc_v = 97;
	tc = tc_v;
	index = 1;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = 48;
	tc = tc_v;
	index++;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = -128;
	tc = tc_v;
	index++;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = 127;
	tc = tc_v;
	index++;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = 128;
	tc = tc_v;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = 254;
	tc = tc_v;
	index++;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = 255;
	tc = tc_v;
	index++;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = -129;
	tc = tc_v;
	index++;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = 256;
	tc = tc_v;
	index++;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	tc_v = -927;
	tc = tc_v;
	index++;

	printf(" Test %d: Real Value: %d | ASCII: %d (%c)\n", index, tc_v, tc, tc);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c", tc);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c", tc);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	char tc1 = 'O';
	char tc2 = 'l';
	char tc3 = 'a';
	index++;

	printf(" Test %d: Ola | ASCII codes: %d, %d, %d\n",index, tc1, tc2, tc3);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c%c%c", tc1, tc2, tc3);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c%c%c", tc1, tc2, tc3);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|                     Tests Char %%c                      |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_strings()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                    Tests Strings %%s                    |\n");
	printf("|--------------------------------------------------------|\n\n");
	
	char	*ts;
	int		count;
	int		index;
	ts = "Ola";
	index = 1;

	printf(" Test %d: String: %s (%d)\n", index, ts, ft_strlen(ts));
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%s", ts);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%s", ts);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	ts = "Ola Mundo";
	index++;

	printf(" Test %d: String: %s (%d)\n", index, ts, ft_strlen(ts));
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%s", ts);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%s", ts);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	char *ts1 = "Ola";
	char *ts2 = " Mundo";
	char *ts3 = " 42!";
	index++;

	printf(" Test %d: Strings: %s (%d) | %s (%d) | %s (%d)\n",
		index, ts1, ft_strlen(ts1), ts2, ft_strlen(ts2), ts3, ft_strlen(ts3));
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%s%s%s", ts1, ts2, ts3);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%s%s%s", ts1, ts2, ts3);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	ts = "\255\024\200\177\055\099\045";
	index++;

	printf(" Test %d: String: %s (%d)\n", index, ts, ft_strlen(ts1));
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%s", ts);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%s", ts);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);

	
	ts = NULL;
	index++;

	printf(" Test %d: String: %s (%d)\n", index, ts, 6);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%s", ts);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%s", ts);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|                    Tests Strings %%s                    |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_pointers()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                   Tests Pointers %%p                    |\n");
	printf("|--------------------------------------------------------|\n\n");

	int		count;
	int		index;
	
	char	c = 'a';
	char	*ptr_c = &c;
	index = 1;

	printf(" Test %d: Pointer Char: ptr_c (%lu)\n", index, sizeof(ptr_c));
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%p", ptr_c);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%p", ptr_c);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	char	*s = "Ola Mundo";
	index++;
	
	printf(" Test %d: String: %s (%lu)\n", index, s, sizeof(s));
	fflush(stdout);
	
	write(1, "   printf    -> ", 16);
	count = printf("%p", s);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);
	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%p", s);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	int		i = 42;
	int		*ptr_i = &i;
	index++;

	printf(" Test %d: Pointer Int: ptr_i (%lu)\n", index, sizeof(ptr_i));
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%p", ptr_i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%p", ptr_i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	void	*ptr_v1 = &ptr_c;
	index++;

	printf(" Test %d: Pointer Void: ptr_v1 (%lu)\n", index, sizeof(ptr_v1));
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%p", ptr_v1);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%p", ptr_v1);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	void	*ptr_v2 = &ptr_i;
	index++;

	printf(" Test %d: Pointer Void: ptr_v2 (%lu)\n", index, sizeof(ptr_v2));
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%p", ptr_v2);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%p", ptr_v2);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	void	*ptr_v3 = NULL;
	index++;

	printf(" Test %d: Pointer Void: NULL (%i)\n", index, 5);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%p", ptr_v3);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%p", ptr_v3);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);

	printf("|--------------------------------------------------------|\n");
	printf("|                   Tests Pointers %%p                    |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_integer_d()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                    Tests Integer %%d                    |\n");
	printf("|--------------------------------------------------------|\n\n");

	int	i;
	int	count;
	int	index;

	i = 0;
	index = 1;

	printf(" Test %d: Integer (d): %d (%d)\n", index, i, 1);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%d", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%d", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = 42;
	index++;

	printf(" Test %d: Integer (d): %d (%d)\n", index, i, 2);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%d", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%d", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = INT_MAX;
	index++;

	printf(" Test %d: Integer (d): %d (%d)\n", index, i, 10);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%d", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%d", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = INT_MIN;
	index++;

	printf(" Test %d: Integer (d): %d (%d)\n", index, i, 11);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%d", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%d", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = 02534;
	index++;

	printf(" Test %d: Integer Octal (d): 02534 > %d (%d)\n", index, i, 4);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%d", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%d", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = 0xF4B3;
	index++;

	printf(" Test %d: Integer Hexa (d): 0xF4B3 > %d (%d)\n", index, i, 5);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%d", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%d", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = -037321;
	index++;

	printf(" Test %d: Integer Octal (d): -037321 > %d (%d)\n", index, i, 6);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%d", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%d", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = -0xFF0A;
	index++;

	printf(" Test %d: Integer Hexa (d): -0xFF0A > %d (%d)\n", index, i, 6);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%d", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%d", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|                    Tests Integer %%d                    |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_integer_i()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                    Tests Integer %%i                    |\n");
	printf("|--------------------------------------------------------|\n\n");

	int	i;
	int	count;
	int	index;

	i = 0;
	index = 1;

	printf(" Test %d: Integer (i): %i (%d)\n", index, i, 1);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%i", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%i", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = 42;
	index++;

	printf(" Test %d: Integer (i): %i (%d)\n", index, i, 2);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%i", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%i", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = INT_MAX;
	index++;

	printf(" Test %d: Integer (i): %i (%d)\n", index, i, 10);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%i", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%i", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = INT_MIN;
	index++;

	printf(" Test %d: Integer (i): %i (%d)\n", index, i, 11);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%i", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%i", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = 02534;
	index++;

	printf(" Test %d: Integer Octal (i): 02534 > %i (%d)\n", index, i, 4);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%i", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%i", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = 0xF4B3;
	index++;

	printf(" Test %d: Integer Octal (i): 0xF4B3 > %i (%d)\n", index, i, 5);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%i", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%i", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = -037321;
	index++;

	printf(" Test %d: Integer Octal (d): -037321 > %i (%d)\n", index, i, 6);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%i", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%i", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	i = -0xFF0A;
	index++;

	printf(" Test %d: Integer Hexa (d): -0xFF0A > %i (%d)\n", index, i, 6);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%i", i);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%i", i);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|                    Tests Integer %%i                    |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_unsigned_integer()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                Tests Unsigned Integer %%u               |\n");
	printf("|--------------------------------------------------------|\n\n");

	unsigned int	u;
	int				count;
	int				index;

	u = 0;
	index = 1;

	printf(" Test %d: Unsigned Integer: %u (%d)\n", index, u, 1);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%u", u);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%u", u);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	u = INT_MAX;
	index++;

	printf(" Test %d: Unsigned Integer: %u (%d)\n", index, u, 10);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%u", u);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%u", u);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	u = INT_MIN;
	index++;

	printf(" Test %d: Unsigned Integer: %i (%d)\n", index, u, 10);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%u", u);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%u", u);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	u = UINT_MAX;
	index++;

	printf(" Test %d: Unsigned Integer: %i (%d)\n", index, u, 10);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%u", u);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%u", u);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	u = 02534;
	index++;

	printf(" Test %d: Unsigned Integer Octal: 02534 > %u (%d)\n", index, u, 4);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%u", u);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%u", u);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	u = 0xF4B3;
	index++;

	printf(" Test %d: Unsigned Integer Hexa: 0xF4B3 > %u (%d)\n", index, u, 5);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%u", u);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%u", u);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);
	

	u = -037321;
	index++;

	printf(" Test %d: Integer Octal: -037321 > %u (%d)\n", index, u, 10);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%u", u);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%u", u);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	u = -0xFF0A;
	index++;

	printf(" Test %d: Integer Hexa (d): -0xFF0A > %u (%d)\n", index, u, 10);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%u", u);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%u", u);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|                Tests Unsigned Integer %%u               |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_hexa_lower()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                  Tests Hexadecimal %%x                  |\n");
	printf("|--------------------------------------------------------|\n\n");

	unsigned int	x;
	int				count;
	int				index;

	x = 0;
	index = 1;

	printf(" Test %d: Hexa (h): %x (%d)\n", index, x, 1);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%x", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%x", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	x = 42;
	index++;

	printf(" Test %d: Hexa (h): %x (%d)\n", index, x, 2);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%x", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%x", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	x = INT_MAX;
	index++;

	printf(" Test %d: Hexa (h): %x (%d)\n", index, x, 8);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%x", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%x", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	x = UINT_MAX;
	index++;

	printf(" Test %d: Hexa (h): %x (%d)\n", index, x, 8);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%x", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%x", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	x = INT_MIN;
	index++;

	printf(" Test %d: Hexa (h): %x (%d)\n", index, x, 8);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%x", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%x", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);

	
	x = 0xF12321F;
	index++;

	printf(" Test %d: Hexa (h): 0xF12321F (%d)\n", index, 7);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%x", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%x", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);

	
	x = 07723723;
	index++;

	printf(" Test %d: Hexa (h): 07723723 > %x (%d)\n", index, x, 6);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%x", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%x", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|                  Tests Hexadecimal %%x                  |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_hexa_upper()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                  Tests Hexadecimal %%X                  |\n");
	printf("|--------------------------------------------------------|\n\n");

	unsigned int	x;
	int				count;
	int				index;

	x = 0;
	index = 1;

	printf(" Test %d: Hexa (h): %X (%d)\n", index, x, 1);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%X", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%X", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	x = 42;
	index++;

	printf(" Test %d: Hexa (h): %X (%d)\n", index, x, 2);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%X", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%X", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	x = INT_MAX;
	index++;

	printf(" Test %d: Hexa (h): %X (%d)\n", index, x, 8);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%X", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%X", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	x = UINT_MAX;
	index++;

	printf(" Test %d: Hexa (h): %X (%d)\n", index, x, 8);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%X", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%X", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	x = INT_MIN;
	index++;

	printf(" Test %d: Hexa (h): %X (%d)\n", index, x, 8);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%X", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%X", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);

	
	x = 0xf12321f;
	index++;

	printf(" Test %d: Hexa (h): 0xf12321f (%d)\n", index, 7);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%X", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%X", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);

	
	x = 07723723;
	index++;

	printf(" Test %d: Hexa (h): 07723723 > %X (%d)\n", index, x, 6);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%X", x);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%X", x);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|                  Tests Hexadecimal %%X                  |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_percent()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                    Tests Percentage %%                  |\n");
	printf("|--------------------------------------------------------|\n");
	
	int	count;
	int	index;
	index = 1;

	printf(" Test %d: %d Percents (%d)\n", index, index, index);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%%");
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%%");
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	index++;

	printf(" Test %d: %d Percents (%d)\n", index, index, index);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%%%%");
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%%%%");
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	index++;

	printf(" Test %d: %d Percents (%d)\n", index, 8, 8);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%%%%%%%%%%%%%%%%");
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%%%%%%%%%%%%%%%%");
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|                    Tests Percentage %%                  |\n");
	printf("|--------------------------------------------------------|\n");
}

void	test_multiple()
{
	printf("|--------------------------------------------------------|\n");
	printf("|               Tests Multiple Conversions               |\n");
	printf("|--------------------------------------------------------|\n\n");

	int		index = 1;
	int		count;
	
	char	tc1 = 'A';
	int		ti1 = 20;
	char	*ts1 = "Ola A!";

	printf("Test%d: %%c%%d  %%s (11)\n", index);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%c%d  %s", tc1, ti1, ts1);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%c%d  %s", tc1, ti1, ts1);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	char	*ts21 = "Ola ";
	char	*ts22 = "Mundo ";
	char	*ts23 = "42 ";
	
	index++;
	printf("Test%d: %%s%%s%%s -- %%p%%%% (26)\n", index);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%s%s%s -- %p%%", ts21, ts22, ts23, ts21);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%s%s%s -- %p%%", ts21, ts22, ts23, ts21);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	void		*tp3 = "42";
	int			i31 = 100;
	int			i32 = -100;
	unsigned int u3 = UINT_MAX;
	
	index++;
	printf("Test%d: %%p%%i%%d !!!! %%%%u%% (33)\n", index);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%p%i%d !!!! %%%u%%", tp3, i31, i32, u3);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%p%i%d !!!! %%%u%%", tp3, i31, i32, u3);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n\n", 2);


	unsigned int x41 = UINT_MAX / 6;
	unsigned int x42 = INT_MIN;
	
	index++;
	printf("Test%d: %%x | %%X - %%x | %%X (37)\n", index);
	fflush(stdout);

	write(1, "   printf    -> ", 16);
	count = printf("%x|%X - %x|%X", x41, x41, x42, x42);
	fflush(stdout);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n\n", 2);

	write(1, "   ft_printf -> ", 17);
	count = ft_printf("%x|%X - %x|%X", x41, x41, x42, x42);
	write(1, " | Characters written: ", 24);
	ft_putnbr(count);
	write(1, "\n", 1);

	write(1, "\n", 1);

	printf("|--------------------------------------------------------|\n");
	printf("|               Tests Multiple Conversions               |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	test_close_fd()
{
	printf("|--------------------------------------------------------|\n");
	printf("|                     Tests Close Fd                     |\n");
	printf("|--------------------------------------------------------|\n\n");

	char			*t1 = "Mundo";
	char			*t2 = "42";
	unsigned int	x = UINT_MAX;

	fclose(stdout);
	fprintf(stderr, "%d\n", printf("Ola %s %s! %x", t1, t2, x));
	fprintf(stderr, "%d\n", ft_printf("Ola %s %s! %x", t1, t2, x));

	printf("|--------------------------------------------------------|\n");
	printf("|                     Tests Close Fd                     |\n");
	printf("|--------------------------------------------------------|\n\n");
}

void	separator()
{
    printf("\n");
    printf("|||====================================================|||\n");
    printf("|||====    ====    ====    ====    ====    ====    ====|||\n");
    printf("|||    ====    ====    ====    ====    ====    ====    |||\n");
    printf("|||====    ====    ====    ====    ====    ====    ====|||\n");
    printf("|||====================================================|||\n");
    printf("\n\n");
}

int main()
{
	test_characters();
	separator();
	test_strings();
	separator();
	test_pointers();
	separator();
	test_integer_d();
	separator();
	test_integer_i();
	separator();
	test_unsigned_integer();
	separator();
	test_hexa_lower();
	separator();
	test_hexa_upper();
	separator();
	test_percent();
	separator();
	test_multiple();
	separator();
	test_close_fd();
}
*/