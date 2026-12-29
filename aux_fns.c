
#include "ft_printf.h"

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

size_t	ft_hexlen(unsigned long n)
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
