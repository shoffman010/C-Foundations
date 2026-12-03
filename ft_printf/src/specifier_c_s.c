/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   specifier_c_s.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: stehoffm                                     +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/26 12:17:15 by stehoffm      #+#    #+#                 */
/*   Updated: 2026/04/02 13:01:35 by stehoffm      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "ft_printf.h"

void	ft_putchar(char c, int *counter)
{
	write(STDOUT_FILENO, &c, 1);
	(*counter)++;
}

void	ft_putstr(char *s, int *counter)
{
	size_t	len_s;

	if (!s)
		s = "(null)";
	len_s = ft_strlen(s);
	write(STDOUT_FILENO, s, len_s);
	(*counter) += len_s;
}
