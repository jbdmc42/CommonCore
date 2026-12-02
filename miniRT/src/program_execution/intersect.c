/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:19:54 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 14:19:55 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_vector	hit_point(const t_ray *ray, double distance)
{
	return (vector_add(ray->origin,
			vector_scale(ray->direction, distance)));
}

static int	sphere_equation(const t_ray *ray, const t_sphere *sphere,
		t_sphere_equation *equation)
{
	equation->offset = vector_sub(ray->origin, sphere->center);
	equation->a = vector_dot(ray->direction, ray->direction);
	if (equation->a <= INTERSECTION_EPSILON)
		return (0);
	equation->half_b = vector_dot(equation->offset, ray->direction);
	equation->c = vector_dot(equation->offset, equation->offset)
		- sphere->diameter * sphere->diameter / 4.0;
	equation->discriminant = equation->half_b * equation->half_b
		- equation->a * equation->c;
	if (equation->discriminant < 0.0)
		return (0);
	return (1);
}

static int	sphere_root(const t_sphere_equation *equation, double *root)
{
	*root = (-equation->half_b - sqrt(equation->discriminant))
		/ equation->a;
	if (*root <= INTERSECTION_EPSILON)
		*root = (-equation->half_b + sqrt(equation->discriminant))
			/ equation->a;
	if (*root <= INTERSECTION_EPSILON || !isfinite(*root))
		return (0);
	return (1);
}

int	intersect_sphere(const t_ray *ray, const t_sphere *sphere,
		double *distance, t_vector *point)
{
	t_sphere_equation	equation;
	double				root;

	if (!ray || !sphere || !distance || !point || sphere->diameter <= 0.0)
		return (0);
	if (!sphere_equation(ray, sphere, &equation))
		return (0);
	if (!sphere_root(&equation, &root))
		return (0);
	*distance = root;
	*point = hit_point(ray, root);
	return (1);
}

int	intersect_plane(const t_ray *ray, const t_plane *plane,
		double *distance, t_vector *point)
{
	t_vector	offset;
	double		denominator;
	double		root;

	if (!ray || !plane || !distance || !point)
		return (0);
	denominator = vector_dot(ray->direction, plane->normal);
	if (fabs(denominator) <= INTERSECTION_EPSILON)
		return (0);
	offset = vector_sub(plane->point, ray->origin);
	root = vector_dot(offset, plane->normal) / denominator;
	if (root <= INTERSECTION_EPSILON || !isfinite(root))
		return (0);
	*distance = root;
	*point = hit_point(ray, root);
	return (1);
}
