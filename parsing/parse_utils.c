/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/30 16:06:16 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:33:44 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	ft_isspace(char c)
{
	return (c == ' ' || (c >= '\t' && c <= '\r'));
}

// true for a line without content or with only a comment
t_bool	is_empty_or_comment(char *line)
{
	while (ft_isspace(*line))
		line++;
	return (*line == '\0' || *line == '#');
}

t_bool	is_rt_extension(char *path)
{
	size_t	length;

	length = ft_strlen(path);
	return (length > 3 && !ft_strncmp(path + length - 3, ".rt", 4));
}
