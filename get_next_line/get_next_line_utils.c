/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line_utils.c                              :+:    :+:            */
/*                                                     +:+                    */
/*   By: stehoffm                                     +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/04/03 10:44:38 by stehoffm      #+#    #+#                 */
/*   Updated: 2026/04/07 12:21:46 by stehoffm      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*join_and_free(char **s1, char *s2)
{
	char	*joined;
	size_t	i;
	size_t	j;

	if (!s1 || !*s1 || !s2)
		return (NULL);
	joined = malloc(ft_strlen(*s1) + ft_strlen(s2) + 1);
	if (!joined)
		return (NULL);
	i = 0;
	while ((*s1)[i])
	{
		joined[i] = (*s1)[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		joined[i + j] = s2[j];
		j++;
	}
	joined[i + j] = '\0';
	free(*s1);
	*s1 = NULL;
	return (joined);
}

char	*ft_substr(const char *s, unsigned int start, size_t len)
{
	char	*substr;
	size_t	i;
	size_t	s_len;

	s_len = 0;
	while (s[s_len])
		s_len++;
	if (start >= s_len)
		len = 0;
	substr = malloc(len + 1);
	if (!substr)
		return (NULL);
	i = 0;
	while (i < len && s[start + i])
	{
		substr[i] = s[start + i];
		i++;
	}
	substr[i] = '\0';
	return (substr);
}

char	*ft_strchr(char *s, char c)
{
	int	i;

	if (!s)
		return (NULL);
	i = 0;
	while (1)
	{
		if (s[i] == c)
			return (s + i);
		if (s[i] == '\0')
			return (NULL);
		i++;
	}
}

size_t	ft_strlen(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len])
		len++;
	return (len);
}

char	*ft_strdup(char *s)
{
	char	*dup;
	size_t	i;

	dup = malloc(ft_strlen(s) + 1);
	if (!dup)
		return (NULL);
	i = 0;
	while (s[i])
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}
