/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free_tools.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/11 19:07:26 by pzinurov          #+#    #+#             */
/*   Updated: 2026/12/24 13:34:13 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	exit_error(int fd, char *line, t_scene *scene, char *message)
{
	if (fd > 2)
		close (fd);
	if (line)
	{
		ft_putstr_fd(line, 2);
		ft_putstr_fd("\n", 2);
	}
	free(line);
	if (scene)
		free_scene_safe(scene);
	ft_putstr_fd("Error\n", 2);
	ft_putstr_fd(message, 2);
	if (!errno)
	{
		ft_putstr_fd("\n", 2);
		exit (1);
	}
	ft_putstr_fd(": ", 2);
	perror(NULL);
	exit (errno);
}

static void	free_objects(void **objects, int count)
{
	int	i;

	i = 0;
	while (objects && i < count)
		free(objects[i++]);
	free(objects);
}

void	free_scene_safe(t_scene *scene)
{
	free_objects((void **)scene->light, scene->light_n);
	free_objects((void **)scene->sphere, scene->sphere_n);
	free_objects((void **)scene->plane, scene->plane_n);
	free_objects((void **)scene->cylinder, scene->cylinder_n);
	free_objects((void **)scene->cone, scene->cone_n);
}
