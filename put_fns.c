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

int	ft_putchar(char c)
{
	return (write(1, &c, 1));
}

int	ft_putstr(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (write(1, &str[i], 1) < 0)
			return (-1);
		i++;
	}
	return (i);
}

int	ft_putnbr(int n)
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

int	ft_putunsigned(unsigned int n)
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

int	ft_puthex(unsigned long n, char base_case, char ispointer)
{
	size_t	i;
	int		count;
	char	*hex;

	if (n == 0 && ispointer == 'y')
		return (ft_putstr("(nil)"));
	if (n == 0 && ispointer != 'y')
		return (ft_putchar('0'));
	i = ft_hexlen(n);
	hex = ft_alloc(n);
	if (!hex)
		return (-1);
	hex[i] = '\0';
	while (n > 0)
	{
		hex[--i] = ft_base16(n, base_case);
		n = n / 16;
	}
	count = 0;
	if (ispointer == 'y')
		count += ft_putstr("0x");
	count += ft_putstr(hex);
	free(hex);
	return (count);
}
