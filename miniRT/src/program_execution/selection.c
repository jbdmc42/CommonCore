/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:32 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 14:18:34 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	select_numbered_object(t_data *data, int keycode)
{
	int	object_index;

	object_index = keycode - XK_1;
	if (object_index >= data->scene.obj_count)
		return (printf("Object %d does not exist.\n",
				object_index + 1), 0);
	if (!data->scene.objs || !data->scene.objs[object_index].obj)
		return (printf("Object %d is not available.\n",
				object_index + 1), 0);
	data->selected_object = object_index;
	printf("Selected object %d (type %d)\n", object_index + 1,
		data->scene.objs[object_index].type);
	return (1);
}

static int	cycle_objects(t_data *data, int keycode)
{
	int	direction;
	int	attempts;

	direction = 1;
	if (keycode == XK_bracketleft || keycode == XK_braceleft
		|| keycode == XK_comma || keycode == XK_minus
		|| keycode == XK_KP_Subtract)
		direction = -1;
	attempts = 0;
	while (attempts < data->scene.obj_count)
	{
		data->selected_object = (data->selected_object + direction
				+ data->scene.obj_count) % data->scene.obj_count;
		if (data->scene.objs
			&& data->scene.objs[data->selected_object].obj)
		{
			printf("Selected object %d (type %d)\n",
				data->selected_object + 1,
				data->scene.objs[data->selected_object].type);
			return (1);
		}
		attempts++;
	}
	printf("No valid objects to select.\n");
	return (0);
}

int	select_object(t_data *data, int keycode)
{
	if (data->scene.obj_count <= 0)
	{
		printf("No objects to select.\n");
		return (0);
	}
	if (keycode >= XK_1 && keycode <= XK_9)
		return (select_numbered_object(data, keycode));
	return (cycle_objects(data, keycode));
}
