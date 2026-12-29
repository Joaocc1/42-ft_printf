/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpires-c <jpires-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:43:47 by jpires-c          #+#    #+#             */
/*   Updated: 2026/12/17 19:55:35 by jpires-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

static int	ft_putstr(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		write(1, &str[i], 1);
		i++;
	}
	return (i);
}

static int	ft_putnbr(int n)
{
	int	count;

	count = 0;
	if (n == -2147483648)
		return (ft_putstr("-2147483648"));
	else
	{
		if (n < 0)
		{
			count += ft_putchar('-');
			n *= -1;
		}
		if (n >= 0 && n <= 9)
			count += ft_putchar(n + '0');
		if (n > 9)
		{
			count += ft_putnbr(n / 10);
			count += ft_putnbr(n % 10);
		}
	}
	return (count);
}

static int	ft_putunsigned(unsigned int n)
{
	int	count;

	count = 0;
	if (n <= 9)
		count += ft_putchar(n + '0');
	if (n > 9)
	{
		count += ft_putunsigned(n / 10);
		count += ft_putunsigned(n % 10);
	}
	return (count);
}

static char	ft_base16(unsigned long n, char char_case)
{
	char	*lower_base;
	char	*upper_base;

	lower_base = "0123456789abcdef";
	upper_base = "0123456789ABCDEF";
	if (char_case == 'l')
		return (lower_base[n % 16]);
	else if (char_case == 'u')
		return (upper_base[n % 16]);
	else
		return ('\0');
}

static size_t	ft_hexlen(unsigned long n)
{
	size_t	count;

	count = 0;
	while(n > 0)
	{
		count++;
		n = n / 16;
	}
	return (count);
}

static size_t	ft_putpointer(unsigned long n)
{
	char	*hex;
	size_t	i;
	size_t	len;
	int		count;

	len = ft_hexlen(n) + 2;
	hex = malloc(len + 1);
	if (!hex)
		return (-1);
	i = len;
	while(n > 2)
	{
		hex[--i] = ft_base16(n, 'l');
		n = n / 16;
	}
	hex[0] = '0';
	hex[1] = 'x';
	hex[len] = '\0';
	count = ft_putstr(hex);
	free(hex);
	return (count);
}

static int	ft_puthex(unsigned long n, char base_case)
{
	size_t	numlen;
	size_t	i;
	char	*hex;
	int		count;

	numlen = ft_hexlen(n);
	i = numlen;
	hex = malloc(numlen);
	if (!hex)
		return (-1);
	while(n > 0)
	{
		hex[--i] = ft_base16(n, base_case);
		n = n / 16;
	}
	hex[numlen] = '\0';
	count = ft_putstr(hex);
	free(hex);
	return (count);
}

int	ft_process_format(char format_type, va_list args)
{
	if (format_type == 'c')
		return (ft_putchar(va_arg(args, int)));
	else if (format_type == 's')
		return (ft_putstr(va_arg(args, char *)));
	else if (format_type == 'd' || format_type == 'i')
		return (ft_putnbr(va_arg(args, int)));
	else if (format_type == 'u')
		return (ft_putunsigned(va_arg(args, unsigned int)));
	else if (format_type == 'p')
		return (ft_putpointer(va_arg(args, unsigned long)));
	else if (format_type == 'x')
		return (ft_puthex(va_arg(args, unsigned long), 'l'));
	else if (format_type == 'X')
		return (ft_puthex(va_arg(args, unsigned long), 'u'));
	else if (format_type == '%')
		return (ft_putchar('%'));
	else
		return (-1);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int	i;
	int	chars;
	int	format_chars;

	va_start(args, format);
	i = 0;
	chars = 0;
	while (format[i] != '\0')
	{
		if (format[i] == '%' && format[i + 1])
		{
			format_chars = ft_process_format(format[i + 1], args);
			if (format_chars >= 0)
				chars += format_chars;
			else
				return (chars);
			i++;
		}
		else
			chars += ft_putchar(format[i]);
		i++;
	}
	va_end(args);
	return (chars);
}

// <=============== TODO =========================>
//
// implement the following

// refactor value that ft_printf returns to input size of all (if pointer value is NULL implement that return value as NULL)

// <============== TESTING =======================>
#include <stdio.h>
int	main(void)
{
	// char			character = 'a';
	// char			*str  = "Hello World";
	// char			*str_null  = NULL;
	// int				number = -123;

	// ft_printf("%s = char: %c; string: %s; digit: %d; int: %i; percent sign: %%;)\n", ftprintf, character, str, number, number);
	// printf("   %s = char: %c; string: %s; digit: %d; int: %i; percent sign: %%;)\n", ogprintf, character, str, number, number);

	// unsigned number
	// ft_printf("ft_printf:\n - unsigned number => %u\n - unsigned -1 => %u\n - zero => %u\n", 4294967294, -1, 0);
	// ft_printf("printf:\n - unsigned number => %u\n - unsigned -1 => %u\n - zero => %u\n", 4294967294, -1, 0);
	//
	// ft_printf("%p\n", str);
	// printf("%p\n", str);
	//
	// ft_printf("%x\n", 255);
	// ft_printf("%X\n", 255);
	// ft_printf("%x\n", 4096);

	int	ftcount;
	int	count;
	ftcount = ft_printf("%x\n", 255);
	ft_printf("%i\n", ftcount);
	count = printf("%x\n", 255);
	printf("%i\n", count);

	return (0);
}
