/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpires-c <jpires-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:43:47 by jpires-c          #+#    #+#             */
/*   Updated: 2026/12/09 16:44:00 by jpires-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int ft_strlen(const char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		i++;
	}
	return (i);
}

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		len;
	int		i;
	char	temp;

	va_start(args, format);
	len = ft_strlen(format);
	i = 0;
	while (i < len)
	{
		if (format[i] == '%')
		{
			temp = va_arg(args, int);
			write(1, &temp, 1);
			i += 2;
		}
		write(1, &format[i], 1);
		i++;
	}
	va_end(args);
	return (i);
}

// <**************** TESTING **********************> //
#include <stdio.h>
int	main(void)
{
	// char	*string = "Hello World";
	char	char1 = 'a';
	char	char2 = 'b';
	char	char3 = 'c';
	int		a = 97;

	write(1, &a, 1);
	write(1, "\n", 1);
	// ft_printf
	ft_printf("Chars: %c, %c, %c, well done!", char1, char2, char3);
	ft_printf("\n");
	// original function
	printf("Chars: %d, %d, %d, well done!", char1, char2, char3);
	printf("\n");

	return (0);
}
