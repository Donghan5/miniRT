/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/12 12:55:24 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:33:44 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	check_int(int fd, char *line, size_t *i)
{
	while (ft_isspace(line[*i]))
		(*i)++;
	if (line[*i] == '-')
		(*i)++;
	if (!ft_isdigit(line[*i]))
		exit_error(fd, line, NULL, "Incorrect number format, wrong symbol");
	while (ft_isdigit(line[*i]))
		(*i)++;
}

static void	check_double(int fd, char *line, size_t *i)
{
	check_int(fd, line, i);
	if (line[*i] != '.')
		return ;
	(*i)++;
	if (!ft_isdigit(line[*i]))
		exit_error(fd, line, NULL, "Error in double format, wrong symbol");
	while (ft_isdigit(line[*i]))
		(*i)++;
}

// moves over the comma between two values, spaces around it are allowed
static void	check_comma(int fd, char *line, size_t *i)
{
	if (!line[*i])
		exit_error(fd, line, NULL, "Missing number data");
	while (ft_isspace(line[*i]))
		(*i)++;
	if (line[*i] != ',')
		exit_error(fd, line, NULL, "Incorrect sequence of three");
	(*i)++;
}

/*
	Checks the values of a line against their expected types:
		i - one int			I - three ints with commas between them
		d - one double		D - three doubles with commas between them
*/
void	check_values(int fd, char *line, size_t *i, char *types)
{
	int	count;

	while (*types)
	{
		count = 1;
		if (*types == 'I' || *types == 'D')
			count = 3;
		while (count > 0)
		{
			if (*types == 'i' || *types == 'I')
				check_int(fd, line, i);
			else
				check_double(fd, line, i);
			count--;
			if (count > 0)
				check_comma(fd, line, i);
		}
		types++;
	}
}
