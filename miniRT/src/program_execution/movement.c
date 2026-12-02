/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:59 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 14:18:59 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	translate_object(t_objects *object, t_vector translation)
{
	if (!object || !object->obj)
		return ;
	if (object->type == 0)
		((t_plane *)object->obj)->point = vector_add(
				((t_plane *)object->obj)->point, translation);
	else if (object->type == 1)
		((t_sphere *)object->obj)->center = vector_add(
				((t_sphere *)object->obj)->center, translation);
	else if (object->type == 2)
		((t_cylinder *)object->obj)->center = vector_add(
				((t_cylinder *)object->obj)->center, translation);
}

int	rotate_object(t_objects *object, int keycode)
{
	if (!object || !object->obj)
		return (0);
	if (object->type == 0)
	{
		((t_plane *)object->obj)->normal = rotate_vector(
				((t_plane *)object->obj)->normal, keycode);
		return (1);
	}
	else if (object->type == 2)
	{
		((t_cylinder *)object->obj)->normal = rotate_vector(
				((t_cylinder *)object->obj)->normal, keycode);
		return (1);
	}
	return (0);
}

int	is_object_selection_key(int keycode)
{
	return (keycode == XK_bracketleft || keycode == XK_bracketright
		|| keycode == XK_braceleft || keycode == XK_braceright
		|| keycode == XK_comma || keycode == XK_period
		|| keycode == XK_minus || keycode == XK_equal
		|| keycode == XK_KP_Subtract || keycode == XK_KP_Add
		|| (keycode >= XK_1 && keycode <= XK_9));
}
