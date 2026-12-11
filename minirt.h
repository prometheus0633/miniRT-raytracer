/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sbat <sbat@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/03 21:14:48 by obouchou          #+#    #+#             */
/*   Updated: 2026/01/05 19:00:45 by sbat             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <mlx.h>
# include <fcntl.h>
# include <limits.h>
# include <math.h>
# include <pthread.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <pthread.h>

//--------------------- MACROS ------------------------
# define MALLOC_TMP 0
# define MALLOC_LASTING 2
# define FREE_TMP 1
# define FREE_LASTING 3
# define K_ESC 65307
# define HEIGHT 600.0
# define WIDTH 800.0
# define OBJECT_MAX 100
# define FORWARD 0
# define BACKWARD 1
# define EPSILON 1e-21f
# define NUM_THREADS 20

# define AMBIENT 0
# define DIFFUSE 1
# define SPECULAR 2
# define RESULT 3
# define MAX_RECURSION_DEPTH 5

# ifndef PI
#  define PI 3.1415926535897932385
# endif

# define ESC 65307
# define ON_MOUSEMOVE 6 // int (*f)(int x, int y, void *param)
# define ON_MOUSEDOWN 4 // int (*f)(int button, int x, int y, void *param)
# define ON_MOUSEUP 5   // int (*f)(int button, int x, int y, void *param)
# define ON_KEYDOWN 2   // int (*f)(int keycode, void *param)
# define ON_KEYUP 3     // int (*f)(int keycode, void *param)
# define ML 1
# define MM 2
# define MU 4
# define MD 5
# define ARROW_U 65362
# define ARROW_D 65364
# define ARROW_R 65363
# define ARROW_L 65361
# define C_KEY 99
# define W_KEY 119
# define A_KEY 97
# define S_KEY 115
# define D_KEY 100
# define Q_KEY 113
# define E_KEY 101
# define L_KEY 108

typedef enum s_type
{
	SPHERE = 1,
	PLANE,
	CYLINDER,
	CONE,
}							t_type;

//--------------------- STRUCTS -----------------------
typedef struct s_data		t_data;

typedef struct s_objects	t_objects;

typedef struct s_truck
{
	void					*ptr;
	struct s_truck			*next;
}							t_truck;

typedef struct s_img
{
	void					*img;
	char					*addr;
	int						bpp;
	int						line_length;
	int						endian;
	int						width;
	int						height;
}							t_img;

typedef struct s_color
{
	float					r;
	float					g;
	float					b;
}							t_color;

typedef struct s_vec2
{
	float					u;
	float					v;
}							t_vec2;

typedef struct s_vec3
{
	float					x;
	float					y;
	float					z;
}							t_vec3;

typedef struct s_ray
{
	t_vec3	pt1; // org point;
	t_vec3	pt2; // point on the direction ;
	t_vec3	direction;
}							t_ray;

typedef struct s_quadratic
{
	double					a;
	double					b;
	double					c;
	double					discr;
	double					root[2];
}							t_quadratic;

typedef struct s_camera
{
	t_vec3					cords;
	t_vec3					vector;
	unsigned int			fov; // horizontal field of view (range: 0 to 180)
	t_vec3					up_world;
	t_vec3					w;
	t_vec3					u;
	t_vec3					v;
	float					viewport_height;
	float					viewport_width;
	t_vec3					bottom_left;
	t_vec3					screen_u;
	t_vec3					screen_v;
	float					aspect_ratio;
	float					focal_length;
	t_vec3					save_cords;
	t_vec3					move;
	t_vec3					save_vector;
	float					angle;
}							t_camera;

typedef struct s_ambient
{
	float					ratio; // ambient lighting ratio (range: 0.0 to 1)
	t_color					color;
}							t_ambient;

typedef struct s_light
{
	t_vec3					cords;
	float					ratio;
	t_color					color;
}							t_light;

typedef struct s_variation
{
	double					min;
	double					max;
}							t_variation;

typedef struct s_info
{
	t_objects				*obj;
	t_vec3					point;
	t_vec3					normal;
	double					t;
	int						front_face;
	int						index;
	int						ignore_index;
}							t_info;

typedef struct s_hit
{
	t_objects				*obj;
	t_ray					*ray;
	t_variation				t;
	t_info					*info;
}							t_hit;

typedef struct s_material
{
	t_color					color;
	double					ambient;
	double					diffuse;
	double					specular;
	double					shininess;
	double					checker;
	double					m_obj;

}							t_material;

typedef struct s_objects
{
	int						type;
	t_vec3					cord;
	t_vec3					rotation;
	t_vec2					scale_cyl;
	t_vec3					scale;
	float					radius;
	t_color					color;
	t_vec3					vnormal;
	t_ray					*ray;
	int						index;
	t_vec3					top_cap;
	t_vec3					btm_cap;
	float					h_cone;
	float					angle_cone;
	t_material				m;
	char					*img_path;
	t_img					texture;
	bool					has_texture;
	char					*bump_path;
	t_img					bump_map;
	bool					has_bump;
	float					step_x;
	float					step_y;
}							t_objects;

struct s_opt_ctx
{
	t_data		*data;
	int			*index;
	int			*i;
	t_objects	*obj;
};

struct s_cone_ctx
{
	t_objects	*cone;
	t_ray		*ray;
	t_variation	var;
	t_info		*info;
	t_quadratic	quad;
	t_vec3		pt[2];
	double		h[2];
};

typedef struct s_light_helper
{
	t_color	eff_color;
	t_vec3	light_vec;
	t_vec3	ref_vec;
	double	lg_d_norm;	
}	t_light_helper;

typedef struct s_parsed
{
	t_camera				cam;
	t_light					*light;
	t_ambient				ambiant;
	t_objects				*obj;
	int						light_count;
}							t_parsed;

typedef struct s_key
{
	int						mousel;
	int						lasttouched;
	int						x;
	int						y;
	int						arrowu;
	int						arrowd;
	int						arrowr;
	int						arrowl;
	int						q_key;
	int						e_key;
	int						a_key;
	int						s_key;
	int						w_key;
	int						d_key;
}							t_key;

typedef struct s_data
{
	void					*mlx;
	void					*win_ptr;
	t_img					img;
	t_vec3					*buff;
	t_parsed				parsed;
	t_light					*light;
	t_ray					ray;
	char					**lines;
	char					**single_line;
	int						obj_count;
	int						frames;
	int						id[(int)WIDTH][(int)HEIGHT];
	int						num_threads;
	t_key					key;
}							t_data;

typedef struct s_thread_data
{
	float					s_x;
	float					s_y;
	int						e_x;
	int						e_y;
	t_camera				*cam;
	t_color					clr;
	t_hit					hit;
	t_data					*data;
}							t_thread_data;

//************************ */ FUNCTIONS ************************

//----------------------- remove later -------------------------
void						print_parsed_scene(t_data *data);

//-----------------VECTORS OPERATIONS ---------------------

t_vec3						add_vec(t_vec3 v1, t_vec3 v2);
t_vec3						sub_vec(t_vec3 v1, t_vec3 v2);
t_vec3						scale_vec(t_vec3 v1, double s);
t_vec3						new_vec(double x, double y, double z);
void						assign_vec(t_vec3 *v1, t_vec3 *v2);
// t_vec3	dot_vec(t_vec3 v1, t_vec3 v2);
double						length_vec(t_vec3 v1);
float						dot_vec(t_vec3 a, t_vec3 b);
t_vec3						normalize(t_vec3 v1);
t_vec3						cross_product(t_vec3 v1, t_vec3 v2);
t_color						scale_clr(t_color v1, double s);
t_vec3						add_vec_clr(t_vec3 v1, t_color v2);
void						print_vec(t_vec3 v, const char *name); // tmp
t_vec3						get_up_vector(t_vec3 forward);
t_vec3						vec_div(t_vec3 vector, float value);
t_vec3						vec_div(t_vec3 vector, float value);
t_vec3						negative_vec(t_vec3 *v);
double						length_vec_sqd(t_vec3 v1);
t_color						dot_vec_clr(t_color a, t_color b);
t_vec3						vector_reflect(t_vec3 v, t_vec3 n);
t_color						new_clr(double r, double g, double b);
t_color						add_clr(t_color v1, t_color v2);
t_vec3						project_vec_plan(t_vec3 v, t_vec3 n);
//-------------------- UTILS ----------------------------------

void						*my_malloc(size_t size, int fn);
void						exitandfree(int exit_status, char *c);
void						cleanup_and_exit(t_data *data,
								int exit_status, char *c);
int							mywhitespace(char c);
void						err_exit(char *msg, int n);
size_t						ft_strlen(const char *s);
int							ft_strncmp(const char *s1, const char *s2,
								size_t n);
int							ft_strcmp(char *s1, char *s2);
char						**ft_split(char *s, char c);
char						**ft_split_two(char *str, char *charset);
size_t						ft_strlcpy(char *dst, const char *src,
								size_t dstsize);
char						*ft_strdup(char *c, int fn);
size_t						ft_strlcat(char *dst, const char *src, size_t size);
char						*join_realloc(char *s1, char *s2, int fn);
void						*ft_memset(void *s, int c, size_t n);
float						ft_atof(const char *str);
int							arr_size(char **arr);
unsigned int				ft_atoi_u(const char *str);
int							ft_atoi(const char *c);
t_color						ft_atocol(char *c);
t_vec3						ft_atocor(char *c);
t_vec3						ft_atovec(char *c);
int							ft_isdigit(int c);
void						put_pixel(t_data *data, int x, int y, int color);
void						*ft_calloc(size_t nmemb, size_t size);
int							is_xpm(char *str);

//------------------- PARSING ----------------------------------
void						parsing(int ac, char **av, t_data *data);
bool						isinrange(float n, float min, float max);

int							light_counter(char **lines);
int							obj_counter(char **lines);
int							check_if_valid(char **lines,
								char c, int min, int max);
void						skip_char(char *line, char c, int *index);
float						parse_number(char *str, int *index, t_data *data);
void						get_content(t_data *data);
void						parse_camera(char **line, t_data *data);
void						parse_ambient(char **line, t_data *data);
void						parse_light(char **line, t_data *data, int *index);
void						parse_cylinder(char **line, t_data *data,
								int *index);
void						cylinder_optional(char **line,
								struct s_opt_ctx *ctx, int argc);
void						parse_sphere(char **line, t_data *data, int *index);
void						parse_plane(char **line, t_data *data, int *index);
void						plane_opt_5(char **line, struct s_opt_ctx *ctx);
void						plane_opt_6(char **line, struct s_opt_ctx *ctx);
void						plane_opt_7(char **line, struct s_opt_ctx *ctx);
void						parse_cone(char **line, t_data *data, int *index);
void						set_mat_default(t_objects *obj, t_data *data);
void						get_mat(char **line, t_data *data, int *index,
								int *i);

//------------------- Materials ------------------------------

t_material					get_material(t_data *data, int index);
void						clamp_color(t_color *c);

//------------------ THREADS ----------------------------------

void						join_threads(t_data *data, pthread_t *t);
void						spawn_threads(t_data *data, pthread_t *t,
								t_thread_data *th);
void						*doraystuff(void *arg);

//------------TMP-----------------
void						print_clr(t_color v, const char *name);// TMP
void						print_material(t_material m);// TMP

//--------------------INTERSECTIONS----------------------------
int							sphere_inter(t_objects *sphere, t_ray *ray,
								t_variation vat, t_info *info);
int							plane_inter(t_objects *plane, t_ray *ray,
								t_variation var, t_info *info);
int							cylinder_inter(t_objects *cyl, t_ray *ray,
								t_variation var, t_info *info);
int							cone_inter(t_objects *cone, t_ray *ray,
								t_variation var, t_info *info);
t_quadratic					find_roots(t_quadratic q);

void						init_hit(t_objects *cyl, t_ray *ray, t_info *info,
								t_hit *hit);
t_quadratic					init_quadratic(t_vec3 btm_ray_prj, t_vec3 ray_vec,
								float radius);
void						if_inside(t_info *info, t_ray *ray,
								t_vec3 *out_normal);
void						upd_hit_info(t_info *info, t_vec3 point,
								t_vec3 cap_bottom, t_vec3 axis);
int							inter_validation(double h, double root, t_hit *hit);
void						set_hit_info(t_hit *hit, double root, t_vec3 point);
int							hit_checker(double root[2], t_hit *hit, int vinter1,
								int vinter2);
int							caps_hitted_helper(t_hit *hit, double t_val,
								t_vec3 pt, int is_btm);

t_quadratic					init_cn_quadr(t_objects *cn, t_ray *ray,
								t_vec3 vorg);

int							set_record(double *closest, t_info *tr,
								t_info *info, int index);
void						cone_commit_hit(struct s_cone_ctx *c);
int							cone_prepare_hit(struct s_cone_ctx *c);
void						set_recor(t_info *info, double root, t_vec3 pt);
int							cc(double height, double root,
								t_variation var, double cn_h);
int							cond(double height[], double root[],
								t_variation var, double h);

void						update_cone_hit_record(t_objects cone, t_ray *ray,
								t_info *info);							
//--------------------    MLX    ------------------------------
t_img						new_mlx_image(void *mlx_ptr);
void						my_mlx_put_pixel(t_img *img, int x, int y,
								unsigned int color);

//--------------------SHADOWS/LIGHT----------------------------
int							is_shadowed(t_vec3 hitpoint, t_data *data,
								int obj_index, t_vec3 light_pos);
t_color						lighting(t_material m, t_light light, t_hit *hit,
								int in_shadow);
void						light_obj(t_color *total,
								t_data *data, t_hit *hit, int in_shadow);
t_vec3						ray_at(t_ray ray, float t);
int							set_record(double *closest, t_info *tr,
								t_info *info, int index);
// void						reflection(t_material *mat, t_data *data,
// 								t_hit *hit, int depth, t_color *local_color);

//------------------- NEW FUNCTIONS ---------------------------
void						ray_trace(t_data *data);
void						init_camera(t_camera *cam);
t_ray						gen_ray(float x, float y, t_camera *cam);
t_color						get_ray_clr(t_data *data, t_hit *hit, float x,
								float y);
unsigned int				color_create_rgb(t_color color);
int							free_exit(t_data *data);

//------------------------------ hooks ------------------------------

void						hooksnshiit(t_data *data);
void						key_hooks(t_data *data);
void						mouse_hookes(t_data *data);
int							move_horizontal(t_data *data,
								t_vec3 *pos, t_camera cam);
int							move_vertical(t_data *data,
								t_vec3 *pos, t_camera cam);
int							keydown(int key, t_data *data);
int							keyup(int key, t_data *data);

t_color						check_checker(t_data *data, t_hit *hit);

//-------------------------------texures ------------------------------
void						get_texture(char *str, t_objects *obj);
void						get_bump_map(char *str, t_objects *obj);
void						init_xpm(t_data *data);
t_color						get_texture_color(t_data *data, t_hit *hit);
void						apply_bump_map(t_data *data, t_hit *hit);
void						get_uv_basis(t_vec3 normal, t_vec3 *u_axis,
								t_vec3 *v_axis);
void						get_sphere_uv(t_hit *hit, t_objects *obj,
								float *u, float *v);
void						get_plane_uv(t_hit *hit, t_objects *obj,
								float *u, float *v);
void						get_cylinder_uv(t_hit *hit, t_objects *obj,
								float *u, float *v);
void						get_cone_uv(t_hit *hit, t_objects *obj,
								float *u, float *v);
void						get_object_uv(t_hit *hit, t_objects *obj,
								float *u, float *v);
t_color						get_pixel_color(t_img *tex, float u, float v);
void						init_xpm(t_data *data);
#endif