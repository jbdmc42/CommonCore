/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect_cylinder.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:20:03 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 14:20:04 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	build_cylinder_side(const t_ray *ray,
		const t_cylinder *cylinder, t_vector axis,
		t_cylinder_side *side)
{
	t_vector	offset;
	t_vector	ray_perpendicular;
	t_vector	offset_perpendicular;

	side->axis = axis;
	offset = vector_sub(ray->origin, cylinder->center);
	side->ray_axis = vector_dot(ray->direction, axis);
	side->offset_axis = vector_dot(offset, axis);
	ray_perpendicular = vector_sub(ray->direction,
			vector_scale(axis, side->ray_axis));
	offset_perpendicular = vector_sub(offset,
			vector_scale(axis, side->offset_axis));
	side->a = vector_dot(ray_perpendicular, ray_perpendicular);
	side->half_b = vector_dot(offset_perpendicular, ray_perpendicular);
	side->c = vector_dot(offset_perpendicular, offset_perpendicular)
		- cylinder->diameter * cylinder->diameter / 4.0;
}

static void	check_cylinder_roots(const t_cylinder *cylinder,
		t_cylinder_side *side, double *closest)
{
	double	discriminant;
	double	root;
	double	axial_position;
	int		i;

	discriminant = side->half_b * side->half_b - side->a * side->c;
	if (discriminant < 0.0)
		return ;
	i = 0;
	while (i < 2)
	{
		root = (-side->half_b + (2 * i - 1) * sqrt(discriminant))
			/ side->a;
		axial_position = side->offset_axis + root * side->ray_axis;
		if (root > INTERSECTION_EPSILON && root < *closest
			&& fabs(axial_position) <= cylinder->height / 2.0
			&& isfinite(root))
			*closest = root;
		i++;
	}
}

static void	check_cylinder_side(const t_ray *ray,
		const t_cylinder *cylinder, t_vector axis, double *closest)
{
	t_cylinder_side	side;

	build_cylinder_side(ray, cylinder, axis, &side);
	if (side.a <= INTERSECTION_EPSILON)
		return ;
	check_cylinder_roots(cylinder, &side, closest);
}

static void	check_cylinder_cap(const t_ray *ray,
		const t_cylinder *cylinder, t_cylinder_cap *cap)
{
	t_vector	cap_center;
	t_vector	from_cap;
	t_vector	radial;
	double		denominator;
	double		root;

	denominator = vector_dot(ray->direction, cap->axis);
	if (fabs(denominator) <= INTERSECTION_EPSILON)
		return ;
	cap_center = vector_add(cylinder->center,
			vector_scale(cap->axis, cap->offset));
	from_cap = vector_sub(cap_center, ray->origin);
	root = vector_dot(from_cap, cap->axis) / denominator;
	if (root <= INTERSECTION_EPSILON || root >= *cap->closest
		|| !isfinite(root))
		return ;
	radial = vector_sub(vector_add(ray->origin,
				vector_scale(ray->direction, root)), cap_center);
	if (vector_dot(radial, radial)
		<= cylinder->diameter * cylinder->diameter / 4.0)
		*cap->closest = root;
}

int	intersect_cylinder(const t_ray *ray, const t_cylinder *cylinder,
		double *distance, t_vector *point)
{
	t_vector			axis;
	double				axis_length;
	double				closest;
	t_cylinder_cap		cap;

	if (!ray || !cylinder || !distance || !point
		|| cylinder->diameter <= 0.0 || cylinder->height <= 0.0)
		return (0);
	axis_length = sqrt(vector_dot(cylinder->normal, cylinder->normal));
	if (axis_length <= INTERSECTION_EPSILON || !isfinite(axis_length))
		return (0);
	axis = vector_scale(cylinder->normal, 1.0 / axis_length);
	closest = INFINITY;
	check_cylinder_side(ray, cylinder, axis, &closest);
	cap.axis = axis;
	cap.closest = &closest;
	cap.offset = cylinder->height / 2.0;
	check_cylinder_cap(ray, cylinder, &cap);
	cap.offset = -cylinder->height / 2.0;
	check_cylinder_cap(ray, cylinder, &cap);
	if (!isfinite(closest))
		return (0);
	*distance = closest;
	*point = vector_add(ray->origin, vector_scale(ray->direction, closest));
	return (1);
}
