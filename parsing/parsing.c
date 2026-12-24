/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/28 17:39:31 by pzinurov          #+#    #+#             */
/*   Updated: 2026/12/24 13:33:44 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*
	Checks the syntax of every line, so the later steps can rely on it.
*/
static t_bool	check_file(int fd)
{
	char	*line;

	line = get_next_line(fd);
	if (!line)
		return (0);
	while (line)
	{
		if (!is_empty_or_comment(line))
			check_line(line, fd);
		free(line);
		line = get_next_line(fd);
	}
	return (1);
}

static char	*parse_line(char *line, t_scene *scene)
{
	char	*values;

	values = line;
	while (ft_isalpha(*values))
		values++;
	if (*line == 'A')
		return (parse_ambient(values, scene));
	if (*line == 'C')
		return (parse_camera(values, scene));
	if (*line == 'L' || *line == 'l')
		return (parse_light(values, scene));
	if (!ft_strncmp(line, "pl", 2))
		return (parse_plane(values, scene));
	if (!ft_strncmp(line, "sp", 2))
		return (parse_sphere(values, scene));
	if (!ft_strncmp(line, "cy", 2))
		return (parse_cylinder(values, scene));
	return (parse_cone(values, scene));
}

static void	parse_file(int fd, t_scene *scene)
{
	char	*line;
	char	*error;

	line = get_next_line(fd);
	while (line)
	{
		if (!is_empty_or_comment(line))
		{
			error = parse_line(line, scene);
			if (error)
				exit_error(fd, line, scene, error);
		}
		free(line);
		line = get_next_line(fd);
	}
}

/*
	The file is read three times: to check it, to count the objects, and to
	fill the scene.
*/
void	parse_scene(char *path, t_scene *scene)
{
	int	fd;

	fd = open(path, O_RDONLY);
	if (fd < 0 || !check_file(fd))
		exit_error(fd, NULL, NULL, OPEN_ERR);
	close(fd);
	init_scene(path, scene);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		exit_error(fd, NULL, scene, OPEN_ERR);
	parse_file(fd, scene);
	close(fd);
}
