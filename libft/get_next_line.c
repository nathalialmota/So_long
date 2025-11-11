/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: nade-lim <nade-lim@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/17 15:19:54 by nade-lim          #+#    #+#             */
/*   Updated: 2025/03/11 16:07:50 by nade-lim         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*extract_after_newline(char *line)
{
	int		i;
	int		j;
	char	*after_newline;

	i = 0;
	while (line[i] != '\0' && line[i] != '\n')
		i++;
	if (line[i] == '\0')
	{
		free(line);
		return (NULL);
	}
	after_newline = (char *)malloc((ft_strlen(line) - i + 1) * sizeof(char));
	if (after_newline == NULL)
		return (NULL);
	i++;
	j = 0;
	while (line[i] != '\0')
		after_newline[j++] = line[i++];
	after_newline[j] = '\0';
	free(line);
	return (after_newline);
}

char	*extract_before_newline(char *line)
{
	int		i;
	int		j;
	char	*before_newline;

	if (line == NULL || line[0] == '\0')
		return (NULL);
	i = 0;
	while (line[i] != '\0' && line[i] != '\n')
		i++;
	if (line[i] == '\n')
		i++;
	before_newline = (char *)malloc((i + 1) * sizeof(char));
	if (before_newline == NULL)
		return (NULL);
	j = 0;
	while (j < i)
	{
		before_newline[j] = line[j];
		j++;
	}
	before_newline[i] = '\0';
	return (before_newline);
}

char	*read_line_from_file(int fd, char *line)
{
	int		read_bytes;
	char	*buffer;
	char	*new_line;

	buffer = (char *)malloc((BUFFER_SIZE + 1) * sizeof(char));
	if (buffer == NULL)
		return (free(line), line = NULL);
	read_bytes = 1;
	while (read_bytes > 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
			return (free(line), free(buffer), line = NULL);
		if (read_bytes == 0)
			return (free(buffer), line);
		buffer[read_bytes] = '\0';
		new_line = ft_strjoin(line, buffer);
		free(line);
		line = new_line;
		if (ft_strchr(line, '\n'))
			return (free(buffer), line);
	}
	free(buffer);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*line;
	char		*next_line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (line == NULL)
		line = ft_strdup("");
	line = read_line_from_file(fd, line);
	if (line == NULL)
		return (NULL);
	next_line = extract_before_newline(line);
	line = extract_after_newline(line);
	return (next_line);
}

// #include <stdio.h>
// #include <fcntl.h>

// int main(void)
// {
// 	int fd;
// 	char *line;
// 	fd = open("test.txt", O_RDONLY);
// 	// fd = 0;
// 	line = get_next_line(fd);
// 		printf("%s\n", line);
// 		free(line);
// 	close(fd);
// 	return (0);
// }