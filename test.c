/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jpires-c <jpires-c@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 17:03:15 by jpires-c          #+#    #+#             */
/*   Updated: 2026/12/09 17:28:16 by jpires-c         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_mockprintf(int n, ...)
{
	int		i;
	va_list	args;

	va_start(args, n);
	i = 0;
	while (i < n)
	{
		write(1, va_arg(args, char), n);
		i++;
	}

	return (0);
}

int main(void)
{
	ft_mockprintf(3, 'a', 'b', 'c');

	return (0);
}