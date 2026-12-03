/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   ft_printf.h                                        :+:    :+:            */
/*                                                     +:+                    */
/*   By: stehoffm                                     +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/03/26 11:26:36 by stehoffm      #+#    #+#                 */
/*   Updated: 2026/04/02 13:01:58 by stehoffm      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H
# include <stdarg.h>
# include <unistd.h>

int		ft_printf(const char *format, ...);
int		handle_specifier(const char *format, int *i, va_list *ap, int *counter);
int		check_specifier(char c);
void	ft_putchar(char c, int *counter);
void	ft_putstr(char *s, int *counter);
void	pointer_conversion(void *ptr, int *counter);
void	unsigned_num_print(unsigned int num, int *counter);
void	base_conversion(unsigned int num, char *base, int *counter);
void	num_print(int num, int *counter);
void	pointer_print(unsigned long long addr, char *base, int *counter);

#endif
