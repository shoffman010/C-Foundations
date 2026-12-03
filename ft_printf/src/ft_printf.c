/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   ft_printf.c                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: stehoffm                                     +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/26 11:26:30 by stehoffm      #+#    #+#                 */
/*   Updated: 2026/04/24 09:37:20 by stehoffm      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "libft.h"

int	handle_specifier(const char *format, int *i, va_list *ap, int *counter);
int	check_specifier(char c);

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		i;
	int		counter;
	int		printed;

	counter = 0;
	i = 0;
	va_start(ap, format);
	while (format[i])
	{
		if (format[i] == '%')
		{
			printed = handle_specifier(&format[i + 1], &i, &ap, &counter);
			if (printed < 0)
				return (va_end(ap), counter);
		}
		else
		{
			ft_putchar(format[i], &counter);
			i++;
		}
	}
	va_end(ap);
	return (counter);
}

int	handle_specifier(const char *format, int *i, va_list *ap, int *counter)
{
	if (format[0] == '\0' && check_specifier(format[0]))
		return (-1);
	if (format[0] == 'c')
		ft_putchar(va_arg(*ap, int), counter);
	else if (format[0] == 's')
		ft_putstr(va_arg(*ap, char *), counter);
	else if (format[0] == 'p')
		pointer_conversion(va_arg(*ap, void *), counter);
	else if (format[0] == 'x' || format[0] == 'X')
	{
		if (format[0] == 'x')
			base_conversion(va_arg(*ap, unsigned int),
				"0123456789abcdef", counter);
		else
			base_conversion(va_arg(*ap, unsigned int),
				"0123456789ABCDEF", counter);
	}
	else if (format[0] == 'd' || format[0] == 'i')
		num_print(va_arg(*ap, int), counter);
	else if (format[0] == 'u')
		unsigned_num_print(va_arg(*ap, unsigned int), counter);
	else if (format[0] == '%')
		ft_putchar('%', counter);
	*i += 2;
	return (0);
}

int	check_specifier(char c)
{
	if (c == 'c' || c == 's' || c == 'p' || c == 'd' || c == 'i'
		|| c == 'u' || c == 'x' || c == 'X' || c == '%')
		return (0);
	else
		return (1);
}
