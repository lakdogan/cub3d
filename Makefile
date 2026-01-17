NAME        = cub3d
CC          = cc
CFLAGS      = -Wall -Wextra -Werror
SRC_DIR     = src
OBJ_DIR     = obj
INC_DIR     = includes
MLX_DIR         = MLX42
MLX_BUILD_DIR   = $(MLX_DIR)/build
MLX_INC         = $(MLX_DIR)/include
MLX_LIB         = $(MLX_BUILD_DIR)/libmlx42.a
LIBFT_DIR       = libft
LIBFT_REPO_URL  = https://github.com/lakdogan/libft.git
LIBFT_LIB       = $(LIBFT_DIR)/libft_ftpf_gnl.a
GARBAGE_INC_DIR = $(LIBFT_DIR)/garbage_collector/inc


SRCS = src/parse/main.c \
       src/parse/player.c \
       src/parse/parsing.c \
       src/parse/parsing_wrappers.c \
       src/parse/utils.c \
       src/parse/validation.c \
	   src/parse/validation_utils.c \
	   src/parse/texture.c \
	   src/parse/rgb.c \
	   src/parse/error_wrappers.c \
       src/graphical/calculations/player_blocked.c \
       src/graphical/calculations/player_move_actions.c \
       src/graphical/calculations/player_rotate.c \
       src/graphical/calculations/player_try_move.c \
       src/graphical/control/hooks/hooks.c \
       src/graphical/control/hooks/misc_hooks.c \
       src/graphical/control/input/mouse_hooks.c \
       src/graphical/control/input/move_hooks.c \
       src/graphical/control/input/rotate_hooks.c \
       src/graphical/control/misc/misc_door.c \
       src/graphical/control/misc/misc_exit.c \
       src/graphical/control/misc/misc_jump.c \
       src/graphical/control/misc/misc_mouse_toggle.c \
       src/graphical/control/misc/misc_swing.c \
       src/graphical/core/dda/dda_dist.c \
       src/graphical/core/dda/dda_finish.c \
       src/graphical/core/dda/dda_step.c \
       src/graphical/core/dda/digital_differential_analyzer.c \
       src/graphical/core/loop/game_loop.c \
       src/graphical/core/render/render.c \
       src/graphical/core/render/render_clear.c \
       src/graphical/core/render/render_jump.c \
       src/graphical/core/render/render_pixel.c \
       src/graphical/core/render/render_weapon_anim.c \
       src/graphical/draw/door/draw_door_overlay.c \
       src/graphical/draw/door/draw_door_overlay_column.c \
       src/graphical/draw/door/draw_door_overlay_init.c \
       src/graphical/draw/door/draw_door_overlay_slice.c \
       src/graphical/draw/floor/draw_floor_fallback.c \
       src/graphical/draw/floor/draw_floor_tex.c \
       src/graphical/draw/floor/draw_floor_tex_utils.c \
       src/graphical/draw/minimap/draw_minimap.c \
       src/graphical/draw/minimap/draw_player.c \
       src/graphical/draw/minimap/minimap_player.c \
       src/graphical/draw/minimap/minimap_view.c \
       src/graphical/draw/ray/column/draw_ray_column.c \
       src/graphical/draw/ray/column/draw_ray_column_depth.c \
       src/graphical/draw/ray/column/draw_ray_column_doors.c \
       src/graphical/draw/ray/column/draw_ray_column_init.c \
       src/graphical/draw/ray/column/draw_ray_column_jump.c \
       src/graphical/draw/ray/column/draw_ray_column_slice.c \
       src/graphical/draw/ray/draw_img_ray.c \
       src/graphical/draw/ray/tex/draw_ray_column_fallback.c \
       src/graphical/draw/ray/tex/draw_ray_column_tex.c \
       src/graphical/draw/ray/tex/draw_ray_column_tex_init.c \
       src/graphical/draw/ray/tex/draw_ray_column_tex_pixels.c \
       src/graphical/draw/weapon/draw_weapon.c \
       src/graphical/draw/weapon/draw_weapon_frame.c \
       src/graphical/draw/weapon/draw_weapon_offsets.c \
       src/graphical/draw/weapon/draw_weapon_pixels.c \
       src/graphical/draw/world/draw_world_bg.c \
       src/graphical/draw/world/draw_world_bg_utils.c \
       src/graphical/init/cleanup_textures.c \
       src/graphical/init/door_buffers.c \
       src/graphical/init/init_mlx.c \
       src/graphical/init/init_mlx_cleanup.c \
       src/graphical/init/init_mlx_door.c \
       src/graphical/init/init_mlx_floor.c \
       src/graphical/init/init_mlx_sky.c \
       src/graphical/init/init_mlx_wall.c \
       src/graphical/init/init_mlx_weapon.c \
       src/graphical/init/init_player.c \
       src/graphical/init/init_ray.c \
       src/graphical/start_game.c \
       src/graphical/utils/dda_utils.c \
       src/graphical/utils/door_init.c \
       src/graphical/utils/door_offset.c \
       src/graphical/utils/door_state.c \
       src/graphical/utils/door_update.c \
       src/graphical/utils/fps_info.c \
       src/graphical/utils/image_utils.c \
       src/graphical/utils/validations.c \
       src/graphical/zombie/draw/zombie_draw.c \
       src/graphical/zombie/draw/zombie_draw_column.c \
       src/graphical/zombie/draw/zombie_draw_limits.c \
       src/graphical/zombie/draw/zombie_draw_offsets.c \
       src/graphical/zombie/draw/zombie_draw_project.c \
       src/graphical/zombie/draw/zombie_draw_size.c \
       src/graphical/zombie/draw/zombie_draw_stripes.c \
       src/graphical/zombie/draw/zombie_draw_texture.c \
       src/graphical/zombie/init/zombie_buffers.c \
       src/graphical/zombie/init/zombie_init.c \
       src/graphical/zombie/init/zombie_init_reset.c \
       src/graphical/zombie/init/zombie_spawn.c \
       src/graphical/zombie/minimap/zombie_minimap.c \
       src/graphical/zombie/move/zombie_blocked.c \
       src/graphical/zombie/move/zombie_knockback.c \
       src/graphical/zombie/move/zombie_move_step.c \
       src/graphical/zombie/path/zombie_bfs.c \
       src/graphical/zombie/path/zombie_pick.c \
       src/graphical/zombie/path/zombie_tile.c \
       src/graphical/zombie/state/zombie_hit.c \
       src/graphical/zombie/state/zombie_state.c \
       src/graphical/zombie/state/zombie_update.c \
       src/graphical/zombie/textures/zombie_textures_cleanup.c \
       src/graphical/zombie/textures/zombie_textures_clear.c \
       src/graphical/zombie/textures/zombie_textures_load.c \
       src/graphical/zombie/textures/zombie_textures_paths.c
	   

OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

MLX_FLAGS   = $(MLX_LIB) -ldl -lglfw -pthread -lm
LIBFT_FLAGS = $(LIBFT_LIB)

all: mlx_build libft_build $(NAME)
	@echo "Build complete."
	@echo "Run with: ./cub3d <map file>"

# ---- MLX42 (auto-clone + build) ---------------------------------------------

MLX_REPO_URL    = https://github.com/codam-coding-college/MLX42.git

# Build the actual library file as a target
$(MLX_LIB): $(MLX_DIR)/CMakeLists.txt
	@cmake -S $(MLX_DIR) -B $(MLX_BUILD_DIR)
	@cmake --build $(MLX_BUILD_DIR) -j4

# If MLX42 isn't cloned yet, clone it (this creates $(MLX_DIR)/CMakeLists.txt)
$(MLX_DIR)/CMakeLists.txt:
	@echo "MLX42 not found -> cloning..."
	@git clone $(MLX_REPO_URL) $(MLX_DIR)

# Convenience target
mlx_build: $(MLX_LIB)

# ---- LIBFT (auto-clone + build) ---------------------------------------------

$(LIBFT_LIB): $(LIBFT_DIR)/Makefile
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR)

$(LIBFT_DIR)/Makefile:
	@echo "libft not found -> cloning..."
	@git clone $(LIBFT_REPO_URL) $(LIBFT_DIR)

libft_build: $(LIBFT_LIB)

# Link the final executable
$(NAME): $(OBJS) $(MLX_LIB) $(LIBFT_LIB)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT_FLAGS) $(MLX_FLAGS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) \
		-I$(INC_DIR) \
		-I$(MLX_INC) \
		-I$(LIBFT_DIR)/inc \
		-I$(GARBAGE_INC_DIR) \
		-c $< -o $@

clean:
	@if [ -d "$(LIBFT_DIR)" ]; then $(MAKE) --no-print-directory -C $(LIBFT_DIR) clean; fi
	@rm -rf $(OBJ_DIR)

fclean: clean
	@if [ -d "$(LIBFT_DIR)" ]; then $(MAKE) --no-print-directory -C $(LIBFT_DIR) fclean; fi
	@rm -f $(NAME)
	@rm -rf $(MLX_DIR) $(LIBFT_DIR)


re: fclean all

.PHONY: all clean fclean re mlx_build libft_build