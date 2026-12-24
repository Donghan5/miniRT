/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_line.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:33:44 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:33:44 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*
	Returns the types of the values that belong to the identifier at the start
	of the line, as described in check_values(), or NULL if it is unknown.
*/
static char	*get_value_types(char *line)
{
	if (!ft_strncmp(line, "A ", 2))
		return ("dI");
	if (!ft_strncmp(line, "C ", 2))
		return ("IDi");
	if (!ft_strncmp(line, "L ", 2) || !ft_strncmp(line, "l ", 2)
		|| !ft_strncmp(line, "sp ", 3))
		return ("DdI");
	if (!ft_strncmp(line, "pl ", 3))
		return ("DDI");
	if (!ft_strncmp(line, "cy ", 3) || !ft_strncmp(line, "co ", 3))
		return ("DDddI");
	return (NULL);
}

/*
	Exits with an error unless the line is a valid element, which may be
	followed by a comment.
*/
void	check_line(char *line, int fd)
{
	char	*types;
	size_t	i;

	types = get_value_types(line);
	if (!types)
		exit_error(fd, line, NULL, "This type is not supported");
	i = 0;
	while (ft_isalpha(line[i]))
		i++;
	check_values(fd, line, &i, types);
	while (ft_isspace(line[i]))
		i++;
	if (line[i] && line[i] != '#')
		exit_error(fd, line, NULL, "Extra symbols");
}
