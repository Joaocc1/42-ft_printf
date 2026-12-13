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

// int	ft_printf(const char *format, ...)
// {
// 	va_list args;
//
// }

static int ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		i++;
	}
	return (i);
}

int	ft_printf(char *str, char c)
{
	int	len;
	int	i;

	len = ft_strlen(str);
	i = 0;
	while (i < len)
	{
		if (str[i] == '%')
		{
			write(1, &c, 1);
			i += 2;
		}
		write(1, &str[i], 1);
		i++;
	}
	return (i);
}

// <**************** TESTING **********************> //
#include <stdio.h>
int	main(void)
{
	// char	*string = "Hello World";
	char	c = 'V';

	// ft_printf
	ft_printf("Char: %c, well done!", c);
	ft_printf("\n", c);
	// original function
	printf("Char: %c, well done!", c);
	printf("\n");

	return (0);
}
