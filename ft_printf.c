/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpires-c <jpires-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:43:47 by jpires-c          #+#    #+#             */
/*   Updated: 2026/12/17 19:42:38 by jpires-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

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

// refactor value that ft_printf returns to input size of all

// • %c Prints a single character.
// • %s Prints a string (as defined by the common C convention).
// • %p The void * pointer argument has to be printed in hexadecimal format.
// • %d Prints a decimal (base 10) number.
// • %i Prints an integer in base 10.
// • %u Prints an unsigned decimal (base 10) number.
// • %x Prints a number in hexadecimal (base 16) lowercase format.
// • %X Prints a number in hexadecimal (base 16) uppercase format.
// • %c Prints a single character.
// • %s Prints a string (as defined by the common C convention).
// • %p The void * pointer argument has to be printed in hexadecimal format.
// • %d Prints a decimal (base 10) number.
// • %i Prints an integer in base 10.
// • %u Prints an unsigned decimal (base 10) number.
// • %x Prints a number in hexadecimal (base 16) lowercase format.
// • %X Prints a number in hexadecimal (base 16) uppercase format.
// • %% Prints a percent sign.

// <============== TESTING =======================>
#include <stdio.h>
int	main(void)
{
	// char	*string = "Hello World";
	char	char1 = 'a';
	char	char2 = 'b';
	char	char3 = 'c';
	char	*str  = "Hello World";
	int		number = -123;
	// int		a = 97;

	// write(1, &a, 1);
	// write(1, "\n", 1);

	// ==== Test single character ====
	// ft_printf
	ft_printf("ft_printf(char): %c, %c, %c, well done!\n", char1, char2, char3);

	// original function
	printf("   printf(char): %c, %c, %c, well done!\n", char1, char2, char3);

	// Test ==== string ====
	// ft_printf
	ft_printf("ft_printf(string): %s\n", str);
	// original function
	printf("   printf(string): %s\n", str);

	// Test ==== number (d / i) ====
	// ft_printf
	ft_printf("ft_printf(integer): %i\n", number);
	ft_printf("ft_printf(digit): %d\n", number);
	// original function
	printf("   printf(integer): %i\n", number);
	printf("   printf(digit): %d\n", number);

	return (0);
}
