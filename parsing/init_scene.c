/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_scene.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:33:44 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:33:44 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*
	Counts the objects of each type, to know how much memory they need.
	Returns 0 if an element that must be unique is defined twice.
*/
static t_bool	count_object(char *line, t_scene *scene, t_unique *unique)
{
	if (!ft_strncmp(line, "sp", 2))
		scene->sphere_n++;
	else if (!ft_strncmp(line, "pl", 2))
		scene->plane_n++;
	else if (!ft_strncmp(line, "cy", 2))
		scene->cylinder_n++;
	else if (!ft_strncmp(line, "co", 2))
		scene->cone_n++;
	else if (*line == 'L' || *line == 'l')
		scene->light_n++;
	if (*line == 'A')
		unique->ambient++;
	else if (*line == 'C')
		unique->camera++;
	else if (*line == 'L')
		unique->light++;
	return (unique->ambient <= 1 && unique->camera <= 1 && unique->light <= 1);
}

static void	count_objects(int fd, t_scene *scene)
{
	char		*line;
	t_unique	unique;

	ft_bzero(&unique, sizeof(unique));
	line = get_next_line(fd);
	while (line)
	{
		if (!is_empty_or_comment(line) && !count_object(line, scene, &unique))
			exit_error(fd, line, NULL,
				"Multiple definitions with capital letter");
		free(line);
		line = get_next_line(fd);
	}
}

/*
	Allocates one array per type. The counters restart at 0, because the parser
	uses them as the index of the next object.
*/
static t_bool	allocate_arrays(t_scene *scene)
{
	scene->light = ft_calloc(scene->light_n + 1, sizeof(t_light *));
	scene->sphere = ft_calloc(scene->sphere_n + 1, sizeof(t_sphere *));
	scene->plane = ft_calloc(scene->plane_n + 1, sizeof(t_plane *));
	scene->cylinder = ft_calloc(scene->cylinder_n + 1, sizeof(t_cylinder *));
	scene->cone = ft_calloc(scene->cone_n + 1, sizeof(t_cone *));
	scene->light_n = 0;
	scene->sphere_n = 0;
	scene->plane_n = 0;
	scene->cylinder_n = 0;
	scene->cone_n = 0;
	return (scene->light && scene->sphere && scene->plane
		&& scene->cylinder && scene->cone);
}

void	init_scene(char *path, t_scene *scene)
{
	int	fd;

	ft_bzero(scene, sizeof(t_scene));
	fd = open(path, O_RDONLY);
	if (fd < 0)
		exit_error(fd, NULL, NULL, OPEN_ERR);
	count_objects(fd, scene);
	close(fd);
	if (!allocate_arrays(scene))
		exit_error(0, NULL, scene, ALLOC_ERR);
}
