/* ************************************************************************** */
/*                                                                            */
/*                                                        ::::::::            */
/*   get_next_line.c                                    :+:    :+:            */
/*                                                     +:+                    */
/*   By: stehoffm                                     +#+                     */
/*                                                   +#+                      */
/*   Created: 2026/04/02 13:22:34 by stehoffm      #+#    #+#                 */
/*   Updated: 2026/04/07 13:43:29 by stehoffm      ########   odam.nl         */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static int	gnl_read_and_append(int fd, char *buffer,
				char **line, char **stash);
static int	gnl_process_buffer(char *buffer, char **line, char **stash);
static char	*gnl_init_line(char **stash);
static char	*gnl_extract_from_stash(char **stash);

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*buffer;
	int			status;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	line = gnl_extract_from_stash(&stash);
	if (line)
		return (line);
	line = gnl_init_line(&stash);
	if (!line)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(line), NULL);
	status = gnl_read_and_append(fd, buffer, &line, &stash);
	free(buffer);
	if (status < 0 || line[0] == '\0')
		return (free(line), NULL);
	return (line);
}

static char	*gnl_extract_from_stash(char **stash)
{
	char	*line;
	char	*rest;
	char	*nl;

	if (!*stash)
		return (NULL);
	nl = ft_strchr(*stash, SEARCH_CHAR);
	if (!nl)
		return (NULL);
	line = ft_substr(*stash, 0, (size_t)(nl - *stash + 1));
	if (!line)
		return (NULL);
	rest = NULL;
	if (*(nl + 1))
		rest = ft_strdup(nl + 1);
	if (*(nl + 1) && !rest)
		return (free(line), NULL);
	free(*stash);
	*stash = rest;
	return (line);
}

// if *stash exists, move ownership into line set *stash = NULL
// otherwise return ft_strdup("")
static char	*gnl_init_line(char **stash)
{
	char	*line;

	if (*stash)
	{
		line = *stash;
		*stash = NULL;
		return (line);
	}
	return (ft_substr("", 0, 0));
}

//1 line incomplete caller should return line
//0 EOF reached, caller should finalize line
//-1 error
static int	gnl_read_and_append(int fd, char *buffer, char **line, char **stash)
{
	ssize_t	bytes_read;
	int		status;

	while (1)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
			return (-1);
		if (bytes_read == 0)
			return (0);
		buffer[bytes_read] = '\0';
		status = gnl_process_buffer(buffer, line, stash);
		if (status != 0)
			return (status);
	}
}
// 1 line incomplete sto and return
// 0 no newline, keep reading
// -1 allocation/error

static int	gnl_process_buffer(char *buffer, char **line, char **stash)
{
	char	*nl;
	char	*tmp;

	nl = ft_strchr(buffer, SEARCH_CHAR);
	if (!nl)
	{
		*line = join_and_free(line, buffer);
		if (!*line)
			return (-1);
		return (0);
	}
	tmp = ft_substr(buffer, 0, (size_t)(nl - buffer + 1));
	if (!tmp)
		return (-1);
	*line = join_and_free(line, tmp);
	free(tmp);
	if (!*line)
		return (-1);
	*stash = NULL;
	if (*(nl + 1))
		*stash = ft_strdup(nl + 1);
	if (*(nl + 1) && !*stash)
		return (-1);
	return (1);
}
/*
		gnl
validate
try extract_from_stash
init_line
allocate buffer
status = read_and_append(...)
free buffer
if status == error -> cleanup
if line empty -> NULL
return line
*/
// if stash contains SEARCH_CHAR create line from start to SEARCH_CHAR
// create new remainder from after SEARCH_CHAR free old stash,
// update stash return line
// if no SEARCH_CHAR in stash -> return NULL
