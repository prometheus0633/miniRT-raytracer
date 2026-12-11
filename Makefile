NAME     = miniRT
CC       = cc
CFLAGS   = -Wall -Wextra -Werror -O2
MLX_FLAGS = -Lmlx_linux -lmlx_Linux -L/usr/lib -Imlx_linux -lXext -lX11 -lm -lz
SRC      = minirt.c \
		g_collector.c\
		parsing/ambiant.c\
		parsing/camera.c\
		parsing/cylinder.c\
		parsing/cylinder_2.c\
		parsing/counters.c\
		parsing/check_valid.c\
		parsing/get_types.c\
		parsing/light.c\
		parsing/number_parser.c\
		parsing/parsing.c\
		parsing/plane.c\
		parsing/plane_2.c\
		parsing/sphere.c\
		parsing/texture_parsing.c\
		parsing/utils_parsing.c\
		parsing/cone.c\
		helper_functions/ft_atof.c\
		helper_functions/ft_atos.c\
		helper_functions/ft_split_2.c\
		helper_functions/ft_split.c\
		helper_functions/join_realloc.c\
		helper_functions/ft_calloc.c\
		vectors_operations/vectors_1.c\
		vectors_operations/vectors_2.c\
		vectors_operations/vectors_3.c\
		vectors_operations/vectors_4.c\
		vectors_operations/vectors_5.c\
		utils.c\
		utils_2.c\
		init_camera.c\
		ray_trace.c\
		r_trace2.c\
		intersections/sphere.c\
		intersections/plane.c\
		intersections/cylinder.c\
		intersections/cyl_utils.c\
		intersections/cyl_utils2.c\
		intersections/cone.c\
		intersections/cone_utils.c\
		components/shading.c\
		components/lighting.c\
		mlx_colors.c\
		key_hook_stuff.c\
		mouse_hook_stuff.c\
		checker_patt.c\
		threads/threads_section.c\
		textures.c\
		movement.c\
		check_toggle.c\
		get_uv.c\
		bump_map.c\
		init_Xpm.c\
		clean_up.c\


MLX = minilibx-linux/libmlx_Linux.a
OBJDIR   = obj
OBJS     = $(SRC:%.c=$(OBJDIR)/%.o)

all: $(NAME)

$(NAME): $(SRC) | $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLX_FLAGS) -o $@ -pthread -lm

$(OBJDIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJDIR) 

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re