/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaobarb <joaobarb@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 16:30:14 by joaobarb          #+#    #+#             */
/*   Updated: 2026/12/02 16:30:15 by joaobarb         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

/* <======================================================================> */
/*                         Macro Declarations                               */
/* <======================================================================> */

/* Window and image dimensions */

# define WIDTH 800
# define HEIGHT 600

/* Return values */

# define E 1
# define S 0
# define U -1

/* Parser value types */

# define RATIO 0
# define ORIENTATION 1
# define FOV 0
# define RGB 1
# define DEF 2

/* Transformation targets */

# define TRANSFORM_CAMERA 0
# define TRANSFORM_LIGHT 1
# define TRANSFORM_OBJECT 2

/* Transformation constants */

# define TRANSLATION_STEP 1.0
# define ROTATION_STEP 0.08726646259971647
# define SIZE_STEP 0.1
# define MIN_OBJECT_SIZE 0.1

/* Rendering constants */

# define INTERSECTION_EPSILON 1e-6
# define SHADOW_BIAS 1e-4

/* <======================================================================> */
/*                         Library Declarations                             */
/* <======================================================================> */

/* Main libraries */

# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <errno.h>
# include <fcntl.h>
# include <string.h>
# include <math.h>
# include <sys/time.h>
# include <X11/keysym.h>
# include <X11/X.h>
# include <X11/Xlib.h>

/* MiniLibX */

# include "./minilibx/mlx.h"

/* Libft */

# include "./libft/libft.h"

/* GetNextLine */

# include "./get_next_line/get_next_line.h"

/* <======================================================================> */
/*                          Struct Declarations                             */
/* <======================================================================> */

/* <======== Mathematical structures =====================================> */

typedef struct s_vector
{
	double	x;
	double	y;
	double	z;
}	t_vector;

typedef struct s_rgb
{
	int	r;
	int	g;
	int	b;
}	t_rgb;

/* <======== Rendering structures ========================================> */

typedef struct s_ray
{
	t_vector	origin;
	t_vector	direction;
}	t_ray;

typedef struct s_camera_frame
{
	t_vector	origin;
	t_vector	forward;
	t_vector	right;
	t_vector	up;
	double		half_view_width;
	double		half_view_height;
}	t_camera_frame;

typedef struct s_hit
{
	double		distance;
	t_vector	point;
	t_vector	normal;
	t_rgb		color;
	int			object_type;
}	t_hit;

/* <======== MiniLibX structures =========================================> */

typedef struct s_mlx
{
	void	*mlxcon;
	void	*window;
	void	*image;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_mlx;

/* MiniLibX native handle prefixes */

typedef struct s_mlx_display_prefix
{
	Display	*display;
}	t_mlx_display_prefix;

typedef struct s_mlx_window_prefix
{
	Window	window;
}	t_mlx_window_prefix;

/* <======== Scene components ============================================> */

typedef struct s_ambient
{
	double	ratio;
	t_rgb	color;
}	t_ambient;

typedef struct s_camera
{
	t_vector	position;
	t_vector	orientation;
	int			fov;
}	t_camera;

typedef struct s_light
{
	t_vector	position;
	double		ratio;
	t_rgb		color;
}	t_light;

/* <======== Object structures ===========================================> */

typedef struct s_cylinder
{
	t_vector	center;
	t_vector	normal;
	double		diameter;
	double		height;
	t_rgb		color;
}	t_cylinder;

typedef struct s_plane
{
	t_vector	point;
	t_vector	normal;
	t_rgb		color;
}	t_plane;

typedef struct s_sphere
{
	t_vector	center;
	double		diameter;
	t_rgb		color;
}	t_sphere;

typedef struct s_objects
{
	int		type;
	void	*obj;
}	t_objects;

/* <======== Main program structures =====================================> */

typedef struct s_scene
{
	t_ambient	ambient;
	t_light		light;
	t_camera	camera;
	t_objects	*objs;
	int			obj_count;
}	t_scene;

typedef struct s_data
{
	t_mlx	mlx;
	t_scene	scene;
	int		transform_target;
	int		selected_object;
}	t_data;

/* <======== Intersection helper structures ==============================> */

typedef struct s_sphere_equation
{
	t_vector	offset;
	double		a;
	double		half_b;
	double		c;
	double		discriminant;
}	t_sphere_equation;

typedef struct s_cylinder_side
{
	t_vector	axis;
	double		ray_axis;
	double		offset_axis;
	double		a;
	double		half_b;
	double		c;
}	t_cylinder_side;

typedef struct s_cylinder_cap
{
	t_vector	axis;
	double		offset;
	double		*closest;
}	t_cylinder_cap;

typedef struct s_scene_intersection
{
	double			closest;
	const t_objects	*closest_object;
	t_hit			closest_hit;
	int				found;
}	t_scene_intersection;

/* <======== Lighting helper structures ==================================> */

typedef struct s_lighting_ratio
{
	double	ambient;
	double	light;
	double	diffuse;
}	t_lighting_ratio;

/* <======================================================================> */
/*                         Function Declarations                           */
/* <======================================================================> */

/* <======== cleanup =====================================================> */

/* free.c */

void		free_objects(t_data *data);

/* <======== input_validation ============================================> */

/* extension.c */

int			input_validation(char *arg);

/* <======== parser ======================================================> */

/* extract_objs.c */

int			extract_plane(t_data *data, char *line);
int			extract_sphere(t_data *data, char *line);
int			extract_cylinder(t_data *data, char *line);

/* extract_scene.c */

void		skip_newline(char *line, int *i);
int			extract_ambient(t_data *data, char *line);
int			extract_camera(t_data *data, char *line);
int			extract_light(t_data *data, char *line);

/* scene_parser.c */

int			parse_scene(t_data *data, const char *scene);

/* <======== program_execution ===========================================> */

/* body.c */

int			program_execution(char *arg);

/* camera_rays.c */

int			initialize_camera_frame(const t_camera *camera,
				t_camera_frame *frame);
int			camera_ray_for_pixel(const t_camera_frame *frame, int x, int y,
				t_ray *ray);

/* image_renderer.c */

int			render_image(t_data *data);

/* initialization.c */

int			initialize_data(t_data *data);
int			initialize_program(t_data *data);

/* intersect.c */

int			intersect_sphere(const t_ray *ray, const t_sphere *sphere,
				double *distance, t_vector *point);
int			intersect_plane(const t_ray *ray, const t_plane *plane,
				double *distance, t_vector *point);

/* intersect_cylinder.c */

int			intersect_cylinder(const t_ray *ray, const t_cylinder *cylinder,
				double *distance, t_vector *point);

/* intersect_scene.c */

int			intersect_scene(const t_scene *scene, const t_ray *ray,
				t_hit *hit);

/* lighting.c */

t_rgb		shade_hit(const t_scene *scene, const t_hit *hit);

/* movement.c */

void		translate_object(t_objects *object, t_vector translation);
int			rotate_object(t_objects *object, int keycode);
int			is_object_selection_key(int keycode);

/* resize.c */

int			is_translation_key(int keycode);
int			is_rotation_key(int keycode);
int			resize_object(t_objects *object, int keycode);

/* rotation.c */

t_vector	rotate_x(t_vector vector, double angle);
t_vector	rotate_y(t_vector vector, double angle);
t_vector	rotate_z(t_vector vector, double angle);
t_vector	rotate_vector(t_vector vector, int keycode);
t_vector	translation_for_key(int keycode);

/* scene_renderer.c */

int			render_scene(t_data *data);

/* selection.c */

int			select_object(t_data *data, int keycode);

/* transform.c */

int			apply_transform_key(t_data *data, int keycode);

/* <======== tools =======================================================> */

/* ft_def_atod.c */

double		ft_def_atod(char *line, int *i, int type);

/* ft_def_atoi.c */

int			ft_def_atoi(char *line, int *i, int type);

/* vector_math1.c */

t_vector	vector_add(t_vector a, t_vector b);
t_vector	vector_sub(t_vector a, t_vector b);
t_vector	vector_mult(t_vector v, double scalar);
t_vector	vector_div(t_vector v, float scalar);

/* vector_math2.c */

double		vector_dot(t_vector a, t_vector b);
t_vector	vector_cross(t_vector a, t_vector b);
double		vector_len(t_vector v);
t_vector	vector_norm(t_vector v);
t_vector	vector_scale(t_vector vector, double scale);

#endif