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

static int	ft_process_format(char format_type, va_list args)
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
		return (ft_puthex(va_arg(args, unsigned long), 'l', 'y'));
	else if (format_type == 'x')
		return (ft_puthex(va_arg(args, unsigned int), 'l', 'n'));
	else if (format_type == 'X')
		return (ft_puthex(va_arg(args, unsigned int), 'u', 'n'));
	else if (format_type == '%')
		return (ft_putchar('%'));
	else
		return (-1);
}

static int	ft_process_char(const char *format, int *i, va_list args)
{
	int	result;

	if (format[*i] == '%' && format[*i + 1])
	{
		result = ft_process_format(format[*i + 1], args);
		(*i)++;
		return (result);
	}
	else
		return (ft_putchar(format[*i]));
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		i;
	int		chars;
	int		format_chars;

	va_start(args, format);
	i = 0;
	chars = 0;
	while (format[i] != '\0')
	{
		format_chars = ft_process_char(format, &i, args);
		if (format_chars >= 0)
			chars += format_chars;
		else
		{
			va_end(args);
			return (-1);
		}
		i++;
	}
	va_end(args);
	return (chars);
}

// <============== TESTING =======================>
// #include <stdio.h>
// int	main(void)
// {
	// char			character = 'a';
	// char			*str  = "Hello World";
	// char			*str_null  = NULL;
	// int				number = -123;

	// ft_printf("%p\n", str);
	// printf("%p\n", str);
	//
	// ft_printf("%x\n", 255);
	// ft_printf("%X\n", 255);
	// ft_printf("%x\n", 4096);

// 	int	ftcount;
// 	int	count;
// 	ftcount = ft_printf("%x\n", -1);
// 	ft_printf("%i\n", ftcount);
// 	count = printf("%x\n", -1);
// 	printf("%i\n", count);
//
// 	return (0);
// }
