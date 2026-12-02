/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 14:19:02 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 14:19:02 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	clamp_color(double channel)
{
	if (channel < 0.0)
		return (0);
	if (channel > 255.0)
		return (255);
	return ((int)channel);
}

static int	shade_channel(int object_channel, int ambient_channel,
		int light_channel, t_lighting_ratio ratio)
{
	double	ambient;
	double	direct;

	ambient = ratio.ambient * ambient_channel / 255.0;
	direct = ratio.light * light_channel / 255.0 * ratio.diffuse;
	return (clamp_color(object_channel * (ambient + direct)));
}

static int	point_is_shadowed(const t_scene *scene, const t_hit *hit,
		t_vector to_light, double light_distance)
{
	t_ray	shadow_ray;
	t_hit	shadow_hit;

	shadow_ray.direction = to_light;
	if (vector_dot(hit->normal, to_light) < 0.0)
		shadow_ray.origin = vector_sub(hit->point,
				vector_scale(hit->normal, SHADOW_BIAS));
	else
		shadow_ray.origin = vector_add(hit->point,
				vector_scale(hit->normal, SHADOW_BIAS));
	if (!intersect_scene(scene, &shadow_ray, &shadow_hit))
		return (0);
	return (shadow_hit.distance < light_distance - SHADOW_BIAS);
}

static double	calculate_diffuse(const t_scene *scene, const t_hit *hit)
{
	t_vector	to_light;
	double		distance;
	double		diffuse;

	to_light = vector_sub(scene->light.position, hit->point);
	distance = vector_len(to_light);
	if (distance <= 0.0 || !isfinite(distance))
		return (0.0);
	to_light = vector_scale(to_light, 1.0 / distance);
	diffuse = vector_dot(hit->normal, to_light);
	if (hit->object_type == 0)
		diffuse = fabs(diffuse);
	else if (diffuse < 0.0)
		diffuse = 0.0;
	if (diffuse > 0.0
		&& point_is_shadowed(scene, hit, to_light, distance))
		diffuse = 0.0;
	return (diffuse);
}

t_rgb	shade_hit(const t_scene *scene, const t_hit *hit)
{
	t_rgb				color;
	t_lighting_ratio	ratio;

	color.r = 0;
	color.g = 0;
	color.b = 0;
	if (!scene || !hit)
		return (color);
	ratio.ambient = scene->ambient.ratio;
	ratio.light = scene->light.ratio;
	ratio.diffuse = calculate_diffuse(scene, hit);
	color.r = shade_channel(hit->color.r, scene->ambient.color.r,
			scene->light.color.r, ratio);
	color.g = shade_channel(hit->color.g, scene->ambient.color.g,
			scene->light.color.g, ratio);
	color.b = shade_channel(hit->color.b, scene->ambient.color.b,
			scene->light.color.b, ratio);
	return (color);
}
