/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_settings.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:33:44 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:33:44 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*
	The parse_ functions fill the scene from the values behind the identifier.
	They return NULL on success or an error message.
*/
char	*parse_ambient(char *cursor, t_scene *scene)
{
	scene->ambient.a_ratio = read_double(&cursor);
	if (!read_color(&cursor, &scene->ambient.color))
		return (RGB_ERR);
	return (NULL);
}

char	*parse_camera(char *cursor, t_scene *scene)
{
	scene->camera.coordinates = read_vec3(&cursor);
	scene->camera.orientation = read_vec3(&cursor);
	scene->camera.c_view = read_double(&cursor);
	return (NULL);
}

char	*parse_light(char *cursor, t_scene *scene)
{
	t_light	*light;

	light = ft_calloc(1, sizeof(t_light));
	if (!light)
		return (ALLOC_ERR);
	scene->light[scene->light_n++] = light;
	light->coordinates = read_vec3(&cursor);
	light->l_brightness = read_double(&cursor);
	if (!read_color(&cursor, &light->color))
		return (RGB_ERR);
	return (NULL);
}
