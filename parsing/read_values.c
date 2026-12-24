/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_values.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: donghank <donghank@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 13:33:44 by donghank          #+#    #+#             */
/*   Updated: 2026/12/24 13:33:44 by donghank         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*
	The functions of this file read values from a line that already passed
	check_line() and move the cursor behind what they read.
*/
double	read_double(char **cursor)
{
	double	value;

	while (ft_isspace(**cursor) || **cursor == ',')
		(*cursor)++;
	value = ft_atod(*cursor);
	while (**cursor == '-' || **cursor == '.' || ft_isdigit(**cursor))
		(*cursor)++;
	return (value);
}

t_vec3	read_vec3(char **cursor)
{
	t_vec3	vector;

	vector.x = read_double(cursor);
	vector.y = read_double(cursor);
	vector.z = read_double(cursor);
	return (vector);
}

/*
	Returns 0 if a component is not between 0 and 255.
*/
t_bool	read_color(char **cursor, t_color *color)
{
	t_vec3	rgb;

	rgb = read_vec3(cursor);
	color->r = (int)fmax(0, fmin(255, rgb.x));
	color->g = (int)fmax(0, fmin(255, rgb.y));
	color->b = (int)fmax(0, fmin(255, rgb.z));
	return (color->r == rgb.x && color->g == rgb.y && color->b == rgb.z);
}
