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

size_t	ft_hexlen(unsigned long n)
{
	size_t	count;

	count = 0;
	while (n > 0)
	{
		count++;
		n = n / 16;
	}
	return (count);
}

char	*ft_alloc(unsigned long n)
{
	size_t	numlen;
	char	*hex;

	numlen = ft_hexlen(n);
	hex = malloc(numlen + 1);
	if (!hex)
		return (NULL);
	else
		return (hex);
}

char	ft_base16(unsigned long n, char char_case)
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
