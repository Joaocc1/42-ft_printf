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

// refactor value that ft_printf returns to input size of all

// • %p The void * pointer argument has to be printed in hexadecimal format.
// • %u Prints an unsigned decimal (base 10) number.
// • %x Prints a number in hexadecimal (base 16) lowercase format.
// • %X Prints a number in hexadecimal (base 16) uppercase format.

// <============== TESTING =======================>
#include <stdio.h>
int	main(void)
{
	char	*ftprintf = "ft_printf";
	char	*ogprintf = "printf";
	char	character = 'a';
	char	*str  = "Hello World";
	int		number = -123;

	ft_printf("%s\n", number);
	// printf("%s\n", number);

	ft_printf("%s = char: %c; string: %s; digit: %d; int: %i; percent sign: %%;)\n", ftprintf, character, str, number, number);
	printf("   %s = char: %c; string: %s; digit: %d; int: %i; percent sign: %%;)\n", ogprintf, character, str, number, number);

	return (0);
}
