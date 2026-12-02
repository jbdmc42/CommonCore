/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_scene.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:19:43 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 14:19:44 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_vector	cylinder_normal(const t_cylinder *cylinder, t_vector point)
{
	t_vector	axis;
	t_vector	offset;
	double		axial_position;

	axis = vector_norm(cylinder->normal);
	offset = vector_sub(point, cylinder->center);
	axial_position = vector_dot(offset, axis);
	if (fabs(fabs(axial_position) - cylinder->height / 2.0) <= 1e-5)
	{
		if (axial_position >= 0.0)
			return (axis);
		return (vector_scale(axis, -1.0));
	}
	return (vector_norm(vector_sub(offset,
				vector_scale(axis, axial_position))));
}

static t_vector	object_normal(const t_objects *object, t_vector point)
{
	t_vector	normal;
	t_vector	offset;

	if (object->type == 0)
		return (vector_norm(((t_plane *)object->obj)->normal));
	if (object->type == 1)
	{
		offset = vector_sub(point, ((t_sphere *)object->obj)->center);
		return (vector_norm(offset));
	}
	if (object->type == 2)
		return (cylinder_normal((t_cylinder *)object->obj, point));
	normal.x = 0.0;
	normal.y = 0.0;
	normal.z = 0.0;
	return (normal);
}

static int	intersect_object(const t_ray *ray, const t_objects *object,
		t_hit *hit)
{
	if (!object || !object->obj)
		return (0);
	if (object->type == 0)
	{
		hit->color = ((t_plane *)object->obj)->color;
		return (intersect_plane(ray, (t_plane *)object->obj,
				&hit->distance, &hit->point));
	}
	if (object->type == 1)
	{
		hit->color = ((t_sphere *)object->obj)->color;
		return (intersect_sphere(ray, (t_sphere *)object->obj,
				&hit->distance, &hit->point));
	}
	if (object->type == 2)
	{
		hit->color = ((t_cylinder *)object->obj)->color;
		return (intersect_cylinder(ray, (t_cylinder *)object->obj,
				&hit->distance, &hit->point));
	}
	return (0);
}

static void	update_scene_hit(const t_ray *ray, const t_objects *object,
		t_scene_intersection *context)
{
	t_hit	candidate;

	if (intersect_object(ray, object, &candidate)
		&& candidate.distance < context->closest)
	{
		context->closest = candidate.distance;
		candidate.object_type = object->type;
		context->closest_hit = candidate;
		context->closest_object = object;
		context->found = 1;
	}
}

int	intersect_scene(const t_scene *scene, const t_ray *ray, t_hit *hit)
{
	t_scene_intersection	context;
	int						i;

	if (!scene || !ray || !hit || (scene->obj_count > 0 && !scene->objs))
		return (0);
	context.closest = INFINITY;
	context.closest_object = NULL;
	context.found = 0;
	i = 0;
	while (i < scene->obj_count)
	{
		update_scene_hit(ray, &scene->objs[i], &context);
		i++;
	}
	if (!context.found)
		return (0);
	*hit = context.closest_hit;
	hit->normal = object_normal(context.closest_object, hit->point);
	return (1);
}
