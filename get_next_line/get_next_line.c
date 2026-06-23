/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jcrespo- <jcrespo-@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 16:42:52 by jcrespo-          #+#    #+#             */
/*   Updated: 2025/12/04 18:24:09 by jcrespo-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*join_free(char *source, const char *additive, int copylength)
{
	int		sourcelength;
	char	*output;

	sourcelength = 0;
	if (source != NULL)
		sourcelength = ft_strlen(source);
	output = malloc(sourcelength + copylength + 1);
	if (!output)
		return (NULL);
	if (source)
	{
		ft_memmove(output, source, sourcelength);
		free(source);
	}
	ft_memmove(output + sourcelength, additive, copylength);
	output[sourcelength + copylength] = '\0';
	return (output);
}

static void	shift_buffer(char *buffer)
{
	int	copyfromoffset;
	int	remainingspace;

	copyfromoffset = 0;
	while (buffer[copyfromoffset] && buffer[copyfromoffset] != '\n')
		copyfromoffset++;
	if (buffer[copyfromoffset] == '\n')
		copyfromoffset++;
	remainingspace = BUFFER_SIZE - copyfromoffset;
	ft_memmove(buffer, buffer + copyfromoffset, remainingspace);
	ft_memset(buffer + remainingspace, '\0', copyfromoffset);
}

static int	fill_buffer(int fd, char *buffer)
{
	int	bytesread;

	if (buffer[0] != '\0')
		return (1);
	bytesread = read(fd, buffer, BUFFER_SIZE);
	if (bytesread <= 0)
		return (bytesread);
	buffer[bytesread] = '\0';
	return (bytesread);
}

static int	retrieve_chunk(char **output, char *buffer)
{
	int	chunk_length;

	chunk_length = length_until_newline(buffer);
	*output = join_free(*output, buffer, chunk_length);
	if (has_newline(buffer))
	{
		shift_buffer(buffer);
		return (1);
	}
	buffer[0] = '\0';
	return (0);
}

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE + 1];
	char		*output;
	int			bytes_read;
	int			newline_found;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	output = NULL;
	bytes_read = 1;
	while (bytes_read > 0)
	{
		bytes_read = fill_buffer(fd, buffer);
		if (bytes_read <= 0)
			break ;
		newline_found = retrieve_chunk(&output, buffer);
		if (newline_found)
			break ;
	}
	return (output);
}

// additive		=	buffer = /0
// source		=	output = NULL
// bytes_read 	=	0

// copylength	= chunk_length = 0
// sourcelength = 0
// File 		= Hello World\n