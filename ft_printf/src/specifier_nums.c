/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   specifier_nums.c                                   :+:    :+:            */
/*                                                     +:+                    */
/*   By: stehoffm                                     +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/27 12:31:29 by stehoffm      #+#    #+#                 */
/*   Updated: 2026/04/02 13:05:36 by stehoffm      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "ft_printf.h"

void	num_print(int num, int *counter)
{
	char		c;
	long long	n;

	n = num;
	if (n < 0)
	{
		ft_putchar('-', counter);
		n = -n;
	}
	if (n >= 10)
		num_print(n / 10, counter);
	c = n % 10 + '0';
	ft_putchar(c, counter);
}

void	base_conversion(unsigned int num, char *base, int *counter)
{
	char				c;
	unsigned long long	n;
	unsigned long long	base_len;

	base_len = (unsigned long long)ft_strlen(base);
	n = num;
	if (n >= base_len)
		base_conversion(n / base_len, base, counter);
	c = base[n % base_len];
	ft_putchar(c, counter);
}

void	unsigned_num_print(unsigned int num, int *counter)
{
	char				c;
	unsigned long long	n;

	n = num;
	if (n >= 10)
		unsigned_num_print(n / 10, counter);
	c = n % 10 + '0';
	ft_putchar(c, counter);
}

void	pointer_conversion(void *ptr, int *counter)
{
	unsigned long long	addr;

	if (ptr == NULL)
	{
		ft_putstr("(nil)", counter);
		return ;
	}
	addr = (unsigned long long)ptr;
	ft_putstr("0x", counter);
	pointer_print(addr, "0123456789abcdef", counter);
}

void	pointer_print(unsigned long long addr, char *base, int *counter)
{
	char	c;
	size_t	base_len;

	if (addr == 0)
		ft_putstr("(null)", counter);
	base_len = ft_strlen(base);
	if (addr >= base_len)
		pointer_print(addr / base_len, base, counter);
	c = base[addr % base_len];
	ft_putchar(c, counter);
}
