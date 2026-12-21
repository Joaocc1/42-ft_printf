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
#include <stddef.h>
#include <stdlib.h>

static int ft_strlen(const char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	return (i);
}

static void	ft_putchar(char c)
{
	write(1, &c, 1);
}

static void	ft_putstr(char * str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
		return ;
	while (str[i] != '\0')
	{
		ft_putchar(str[i]);
		i++;
	}
}

static void	ft_putnbr(int n)
{
	if (n == -2147483648)
		ft_putstr("-2147483648");
	else
	{
		if (n < 0)
		{
			ft_putchar('-');
			n *= -1;
		}
		if (n >= 0 && n <= 9)
			ft_putchar(n + '0');
		if (n > 9)
		{
			ft_putnbr(n / 10);
			ft_putnbr(n % 10);
		}
	}
}

static void	ft_putunsigned(unsigned int n)
{
	if (n <= 9)
		ft_putchar(n + '0');
	if (n > 9)
	{
		ft_putunsigned(n / 10);
		ft_putunsigned(n % 10);
	}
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

static void	ft_putpointer(unsigned long n)
{
	char	*hex;
	int		i;

	hex = malloc(9);
	if (!hex)
		return ;
	i = 8;
	while(n > 2)
	{
		hex[--i] = ft_base16(n, 'l');
		n = n / 16;
	}
	hex[0] = '0';
	hex[1] = 'x';
	hex[8] = '\0';
	ft_putstr(hex);
	free(hex);
}

static void	ft_puthex(unsigned long n, char base_case)
{
	size_t	numlen;
	size_t	i;
	char	*hex;

	numlen = ft_hexlen(n);
	i = numlen;
	hex = malloc(numlen);
	if (!hex)
		return ;
	while(n > 0)
	{
		hex[--i] = ft_base16(n, base_case);
		n = n / 16;
	}
	hex[numlen] = '\0';
	ft_putstr(hex);
	free(hex);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;
	int		i;

	va_start(args, format);
	len = ft_strlen(format);
	i = 0;
	while (i < len)
	{
		if (format[i] == '%')
		{
			if (format[i + 1] == 'c')
				ft_putchar(va_arg(args, int));
			if (format[i + 1] == 's')
				ft_putstr(va_arg(args, char *));
			if (format[i + 1] == 'd' || format[i + 1] == 'i')
				ft_putnbr(va_arg(args, int));
			if (format[i + 1] == 'u')
				ft_putunsigned(va_arg(args, unsigned int));
			if (format[i + 1] == 'p')
				ft_putpointer(va_arg(args, unsigned long));
			if (format[i + 1] == 'x')
				ft_puthex(va_arg(args, unsigned long), 'l');
			if (format[i + 1] == 'X')
				ft_puthex(va_arg(args, unsigned long), 'u');
			if (format[i + 1] == '%')
				ft_putchar('%');
			i += 2;
		}
		ft_putchar(format[i]);
		i++;
	}
	va_end(args);
	return (i);
}

// <=============== TODO =========================>
//
// implement the following

// refactor value that ft_printf returns to input size of all (if pointer value is NULL implement that return value as NULL)

// • %p The void * pointer argument has to be printed in hexadecimal format.
// • %x Prints a number in hexadecimal (base 16) lowercase format.
// • %X Prints a number in hexadecimal (base 16) uppercase format.

// <============== TESTING =======================>
#include <stdio.h>
int	main(void)
{
	// char			character = 'a';
	char			*str  = "Hello World";
	// char			*str_null  = NULL;
	// int				number = -123;

	// ft_printf("%s = char: %c; string: %s; digit: %d; int: %i; percent sign: %%;)\n", ftprintf, character, str, number, number);
	// printf("   %s = char: %c; string: %s; digit: %d; int: %i; percent sign: %%;)\n", ogprintf, character, str, number, number);

	// unsigned number
	ft_printf("ft_printf:\n - unsigned number => %u\n - unsigned -1 => %u\n - zero => %u\n", 4294967295, -1, 0);
	ft_printf("   printf:\n - unsigned number => %u\n - unsigned -1 => %u\n - zero => %u\n", 4294967294, -1, 0);

	ft_printf("%p\n", str);
	printf("%p\n", str);

	ft_printf("%x\n", 255);
	ft_printf("%X\n", 255);
	ft_printf("%x\n", 4096);

	return (0);
}
