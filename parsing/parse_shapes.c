/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_shapes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:33:44 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:33:44 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

char	*parse_sphere(char *cursor, t_scene *scene)
{
	t_sphere	*sphere;

	sphere = ft_calloc(1, sizeof(t_sphere));
	if (!sphere)
		return (ALLOC_ERR);
	scene->sphere[scene->sphere_n++] = sphere;
	sphere->coordinates = read_vec3(&cursor);
	sphere->sp_diameter = read_double(&cursor);
	if (!read_color(&cursor, &sphere->color))
		return (RGB_ERR);
	return (NULL);
}

char	*parse_plane(char *cursor, t_scene *scene)
{
	t_plane	*plane;

	plane = ft_calloc(1, sizeof(t_plane));
	if (!plane)
		return (ALLOC_ERR);
	scene->plane[scene->plane_n++] = plane;
	plane->coordinates = read_vec3(&cursor);
	plane->normal_vector = read_vec3(&cursor);
	if (!read_color(&cursor, &plane->color))
		return (RGB_ERR);
	return (NULL);
}

char	*parse_cylinder(char *cursor, t_scene *scene)
{
	t_cylinder	*cylinder;

	cylinder = ft_calloc(1, sizeof(t_cylinder));
	if (!cylinder)
		return (ALLOC_ERR);
	scene->cylinder[scene->cylinder_n++] = cylinder;
	cylinder->coordinates = read_vec3(&cursor);
	cylinder->axis_vector = read_vec3(&cursor);
	cylinder->cy_diameter = read_double(&cursor);
	cylinder->cy_height = read_double(&cursor);
	if (!read_color(&cursor, &cylinder->color))
		return (RGB_ERR);
	return (NULL);
}

char	*parse_cone(char *cursor, t_scene *scene)
{
	t_cone	*cone;

	cone = ft_calloc(1, sizeof(t_cone));
	if (!cone)
		return (ALLOC_ERR);
	scene->cone[scene->cone_n++] = cone;
	cone->coordinates = read_vec3(&cursor);
	cone->axis_vector = read_vec3(&cursor);
	cone->co_diameter = read_double(&cursor);
	cone->co_height = read_double(&cursor);
	if (!read_color(&cursor, &cone->color))
		return (RGB_ERR);
	return (NULL);
}
