/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   transform.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:18:36 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 14:18:36 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	switch_transform_target(t_data *data)
{
	data->transform_target = (data->transform_target + 1) % 3;
	if (data->transform_target == TRANSFORM_CAMERA)
		printf("Transform target: camera\n");
	else if (data->transform_target == TRANSFORM_LIGHT)
		printf("Transform target: light\n");
	else
		printf("Transform target: object %d\n", data->selected_object);
	return (0);
}

static int	apply_translation(t_data *data, int keycode)
{
	t_vector	translation;

	translation = translation_for_key(keycode);
	if (data->transform_target == TRANSFORM_CAMERA)
		data->scene.camera.position = vector_add(
				data->scene.camera.position, translation);
	else if (data->transform_target == TRANSFORM_LIGHT)
		data->scene.light.position = vector_add(
				data->scene.light.position, translation);
	else if (data->selected_object >= 0
		&& data->selected_object < data->scene.obj_count)
		translate_object(&data->scene.objs[data->selected_object],
			translation);
	return (1);
}

static int	apply_rotation(t_data *data, int keycode)
{
	if (data->transform_target == TRANSFORM_CAMERA)
		data->scene.camera.orientation = rotate_vector(
				data->scene.camera.orientation, keycode);
	else if (data->transform_target == TRANSFORM_OBJECT
		&& data->selected_object >= 0
		&& data->selected_object < data->scene.obj_count)
		return (rotate_object(
				&data->scene.objs[data->selected_object], keycode));
	else
		return (0);
	return (1);
}

int	apply_transform_key(t_data *data, int keycode)
{
	if (!data)
		return (0);
	if (keycode == XK_Tab)
		return (switch_transform_target(data));
	if (data->transform_target == TRANSFORM_OBJECT
		&& is_object_selection_key(keycode))
		return (select_object(data, keycode));
	if (data->transform_target == TRANSFORM_OBJECT
		&& data->selected_object >= 0
		&& data->selected_object < data->scene.obj_count
		&& (keycode == XK_t || keycode == XK_g
			|| keycode == XK_y || keycode == XK_h))
		return (resize_object(
				&data->scene.objs[data->selected_object], keycode));
	if (is_translation_key(keycode))
		return (apply_translation(data, keycode));
	if (is_rotation_key(keycode))
		return (apply_rotation(data, keycode));
	return (0);
}
