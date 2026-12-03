/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.h                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: stehoffm                                     +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/04/03 15:08:24 by stehoffm      #+#    #+#                 */
/*   Updated: 2026/04/07 12:21:32 by stehoffm      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# ifndef SEARCH_CHAR
#  define SEARCH_CHAR '\n'
# endif
# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>

char	*get_next_line(int fd);
char	*join_and_free(char **s1, char *s2);
char	*ft_substr(const char *s, unsigned int start, size_t len);
char	*ft_strchr(char *s, char c);
char	*ft_strdup(char *s);
size_t	ft_strlen(const char *s);

#endif
