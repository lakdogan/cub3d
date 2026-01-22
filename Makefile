NAME        = cub3d
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

MANDATORY_DIR     = mandatory
BONUS_DIR         = bonus
MANDATORY_SRC_DIR = $(MANDATORY_DIR)/src
BONUS_SRC_DIR     = $(BONUS_DIR)/src
MANDATORY_INC_DIR = $(MANDATORY_DIR)/includes
BONUS_INC_DIR     = $(BONUS_DIR)/includes

OBJ_DIR       = obj
OBJ_BONUS_DIR = obj_bonus

MLX_DIR       = MLX42
MLX_BUILD_DIR = $(MLX_DIR)/build
MLX_INC       = $(MLX_DIR)/include
MLX_LIB       = $(MLX_BUILD_DIR)/libmlx42.a

LIBFT_DIR       = libft
LIBFT_REPO_URL  = https://github.com/lakdogan/libft.git
LIBFT_LIB       = $(LIBFT_DIR)/libft_ftpf_gnl.a
GARBAGE_INC_DIR = $(LIBFT_DIR)/garbage_collector/inc

INCLUDES_MANDATORY = -I$(MANDATORY_INC_DIR) -I$(MLX_INC) -I$(LIBFT_DIR)/inc \
	-I$(GARBAGE_INC_DIR)
INCLUDES_BONUS = -I$(BONUS_INC_DIR) -I$(MLX_INC) -I$(LIBFT_DIR)/inc \
	-I$(GARBAGE_INC_DIR)

MANDATORY_SRCS = $(MANDATORY_SRC_DIR)/parse/main.c \
	$(MANDATORY_SRC_DIR)/parse/player.c \
	$(MANDATORY_SRC_DIR)/parse/parsing.c \
	$(MANDATORY_SRC_DIR)/parse/parsing_wrappers.c \
	$(MANDATORY_SRC_DIR)/parse/utils.c \
	$(MANDATORY_SRC_DIR)/parse/validation.c \
	$(MANDATORY_SRC_DIR)/parse/validation_utils.c \
	$(MANDATORY_SRC_DIR)/parse/texture.c \
	$(MANDATORY_SRC_DIR)/parse/rgb.c \
	$(MANDATORY_SRC_DIR)/parse/error_wrappers.c \
	$(MANDATORY_SRC_DIR)/graphical/calculations/player_move_actions.c \
	$(MANDATORY_SRC_DIR)/graphical/calculations/player_rotate.c \
	$(MANDATORY_SRC_DIR)/graphical/calculations/player_try_move.c \
	$(MANDATORY_SRC_DIR)/graphical/control/hooks/hooks.c \
	$(MANDATORY_SRC_DIR)/graphical/control/hooks/misc_hooks.c \
	$(MANDATORY_SRC_DIR)/graphical/control/input/move_hooks.c \
	$(MANDATORY_SRC_DIR)/graphical/control/input/rotate_hooks.c \
	$(MANDATORY_SRC_DIR)/graphical/control/misc/misc_exit.c \
	$(MANDATORY_SRC_DIR)/graphical/core/dda/dda_dist.c \
	$(MANDATORY_SRC_DIR)/graphical/core/dda/dda_finish.c \
	$(MANDATORY_SRC_DIR)/graphical/core/dda/dda_step.c \
	$(MANDATORY_SRC_DIR)/graphical/core/dda/digital_differential_analyzer.c \
	$(MANDATORY_SRC_DIR)/graphical/core/loop/game_loop.c \
	$(MANDATORY_SRC_DIR)/graphical/core/render/render.c \
	$(MANDATORY_SRC_DIR)/graphical/core/render/render_pixel.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/ray/column/draw_ray_column.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/ray/column/draw_ray_column_init.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/ray/column/draw_ray_column_slice.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/ray/tex/draw_ray_column_tex.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/ray/tex/draw_ray_column_tex_init.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/ray/tex/draw_ray_column_tex_pixels.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/ray/draw_img_ray.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/world/draw_world_bg.c \
	$(MANDATORY_SRC_DIR)/graphical/draw/world/draw_world_bg_utils.c \
	$(MANDATORY_SRC_DIR)/graphical/init/cleanup_textures.c \
	$(MANDATORY_SRC_DIR)/graphical/init/init_mlx.c \
	$(MANDATORY_SRC_DIR)/graphical/init/init_mlx_cleanup.c \
	$(MANDATORY_SRC_DIR)/graphical/init/init_mlx_wall.c \
	$(MANDATORY_SRC_DIR)/graphical/init/init_player.c \
	$(MANDATORY_SRC_DIR)/graphical/init/init_player_spawn.c \
	$(MANDATORY_SRC_DIR)/graphical/init/init_ray.c \
	$(MANDATORY_SRC_DIR)/graphical/start_game.c \
	$(MANDATORY_SRC_DIR)/graphical/utils/dda_utils.c \
	$(MANDATORY_SRC_DIR)/graphical/utils/image_utils.c \
	$(MANDATORY_SRC_DIR)/graphical/utils/validations.c

BONUS_SRCS = $(BONUS_SRC_DIR)/parse/main_bonus.c \
	$(BONUS_SRC_DIR)/parse/player_bonus.c \
	$(BONUS_SRC_DIR)/parse/parsing_bonus.c \
	$(BONUS_SRC_DIR)/parse/parsing_wrappers_bonus.c \
	$(BONUS_SRC_DIR)/parse/utils_bonus.c \
	$(BONUS_SRC_DIR)/parse/validation_bonus.c \
	$(BONUS_SRC_DIR)/parse/validation_utils_bonus.c \
	$(BONUS_SRC_DIR)/parse/texture_bonus.c \
	$(BONUS_SRC_DIR)/parse/rgb_bonus.c \
	$(BONUS_SRC_DIR)/parse/error_wrappers_bonus.c \
	$(BONUS_SRC_DIR)/graphical/calculations/player_blocked_bonus.c \
	$(BONUS_SRC_DIR)/graphical/calculations/player_move_actions_bonus.c \
	$(BONUS_SRC_DIR)/graphical/calculations/player_rotate_bonus.c \
	$(BONUS_SRC_DIR)/graphical/calculations/player_try_move_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/hooks/hooks_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/hooks/misc_hooks_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/input/mouse_hooks_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/input/move_hooks_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/input/rotate_hooks_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/misc/misc_door_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/misc/misc_exit_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/misc/misc_jump_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/misc/misc_mouse_toggle_bonus.c \
	$(BONUS_SRC_DIR)/graphical/control/misc/misc_swing_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/dda/dda_dist_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/dda/dda_finish_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/dda/dda_step_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/dda/digital_differential_analyzer_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/loop/game_loop_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/render/render_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/render/render_clear_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/render/render_jump_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/render/render_pixel_bonus.c \
	$(BONUS_SRC_DIR)/graphical/core/render/render_weapon_anim_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/door/draw_door_overlay_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/door/draw_door_overlay_column_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/door/draw_door_overlay_init_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/door/draw_door_overlay_slice_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/floor/draw_floor_tex_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/floor/draw_floor_tex_utils_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/minimap/draw_minimap_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/minimap/draw_player_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/minimap/minimap_player_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/minimap/minimap_view_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/column/draw_ray_column_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/column/draw_ray_column_depth_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/column/draw_ray_column_doors_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/column/draw_ray_column_init_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/column/draw_ray_column_jump_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/column/draw_ray_column_slice_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/draw_img_ray_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/tex/draw_ray_column_tex_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/tex/draw_ray_column_tex_init_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/ray/tex/draw_ray_column_tex_pixels_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/weapon/draw_weapon_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/weapon/draw_weapon_frame_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/weapon/draw_weapon_offsets_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/weapon/draw_weapon_pixels_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/world/draw_world_bg_bonus.c \
	$(BONUS_SRC_DIR)/graphical/draw/world/draw_world_bg_utils_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/cleanup_textures_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/door_buffers_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_mlx_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_mlx_cleanup_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_mlx_door_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_mlx_floor_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_mlx_sky_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_mlx_wall_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_mlx_weapon_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_player_bonus.c \
	$(BONUS_SRC_DIR)/graphical/init/init_ray_bonus.c \
	$(BONUS_SRC_DIR)/graphical/start_game_bonus.c \
	$(BONUS_SRC_DIR)/graphical/utils/dda_utils_bonus.c \
	$(BONUS_SRC_DIR)/graphical/utils/door_init_bonus.c \
	$(BONUS_SRC_DIR)/graphical/utils/door_offset_bonus.c \
	$(BONUS_SRC_DIR)/graphical/utils/door_state_bonus.c \
	$(BONUS_SRC_DIR)/graphical/utils/door_update_bonus.c \
	$(BONUS_SRC_DIR)/graphical/utils/fps_info_bonus.c \
	$(BONUS_SRC_DIR)/graphical/utils/image_utils_bonus.c \
	$(BONUS_SRC_DIR)/graphical/utils/validations_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/draw/zombie_draw_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/draw/zombie_draw_column_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/draw/zombie_draw_limits_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/draw/zombie_draw_offsets_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/draw/zombie_draw_project_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/draw/zombie_draw_size_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/draw/zombie_draw_stripes_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/draw/zombie_draw_texture_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/init/zombie_buffers_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/init/zombie_init_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/init/zombie_init_reset_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/init/zombie_spawn_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/minimap/zombie_minimap_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/move/zombie_blocked_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/move/zombie_knockback_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/move/zombie_move_step_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/path/zombie_bfs_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/path/zombie_pick_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/path/zombie_tile_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/state/zombie_hit_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/state/zombie_state_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/state/zombie_update_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/textures/zombie_textures_cleanup_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/textures/zombie_textures_clear_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/textures/zombie_textures_load_bonus.c \
	$(BONUS_SRC_DIR)/graphical/zombie/textures/zombie_textures_paths_bonus.c

MANDATORY_OBJS = $(MANDATORY_SRCS:$(MANDATORY_SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
BONUS_OBJS = $(BONUS_SRCS:$(BONUS_SRC_DIR)/%.c=$(OBJ_BONUS_DIR)/%.o)

$(OBJ_DIR)/%.o: $(MANDATORY_SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES_MANDATORY) -c $< -o $@

$(OBJ_BONUS_DIR)/%.o: $(BONUS_SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDES_BONUS) -c $< -o $@

MLX_FLAGS   = $(MLX_LIB) -ldl -lglfw -pthread -lm
LIBFT_FLAGS = $(LIBFT_LIB)

all: mlx_build libft_build $(NAME)
	@echo "                      ░██         ░██████         ░██ "
	@echo "                      ░██        ░██   ░██        ░██ "
	@echo " ░███████  ░██    ░██ ░████████        ░██  ░████████ "
	@echo "░██    ░██ ░██    ░██ ░██    ░██   ░█████  ░██    ░██ "
	@echo "░██        ░██    ░██ ░██    ░██       ░██ ░██    ░██ "
	@echo "░██    ░██ ░██   ░███ ░███   ░██ ░██   ░██ ░██   ░███ "
	@echo " ░███████   ░█████░██ ░██░█████   ░██████   ░█████░██ "
	@echo "              A 42 project by @lakdogan and @dabierma."
	@echo ""
	@echo "Instructions:"
	@echo "Run with: ./cub3d <maps/filepath>"
	@echo "Bonus: recompile with <make bonus> to test all features"
                                                              
$(NAME): $(MANDATORY_OBJS) $(MLX_LIB) $(LIBFT_LIB)
	@$(CC) $(CFLAGS) $(MANDATORY_OBJS) $(LIBFT_FLAGS) $(MLX_FLAGS) -o $(NAME)

bonus: mlx_build libft_build $(BONUS_OBJS)
	@$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT_FLAGS) $(MLX_FLAGS) -o $(NAME)
	@echo "Bonus build complete."
	@echo "                      ░██         ░██████         ░██ "
	@echo "                      ░██        ░██   ░██        ░██ "
	@echo " ░███████  ░██    ░██ ░████████        ░██  ░████████ "
	@echo "░██    ░██ ░██    ░██ ░██    ░██   ░█████  ░██    ░██ "
	@echo "░██        ░██    ░██ ░██    ░██       ░██ ░██    ░██ "
	@echo "░██    ░██ ░██   ░███ ░███   ░██ ░██   ░██ ░██   ░███ "
	@echo " ░███████   ░█████░██ ░██░█████   ░██████   ░█████░██ "
	@echo "              A 42 project by @lakdogan and @dabierma."
	@echo ""
	@echo "Instructions:"
	@echo "Run with: ./cub3d <maps/filepath>"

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

clean:
	@if [ -d "$(LIBFT_DIR)" ]; then $(MAKE) --no-print-directory -C $(LIBFT_DIR) clean; fi
	@rm -rf $(OBJ_DIR) $(OBJ_BONUS_DIR)

fclean: clean
	@if [ -d "$(LIBFT_DIR)" ]; then $(MAKE) --no-print-directory -C $(LIBFT_DIR) fclean; fi
	@rm -f $(NAME)
	@rm -rf $(MLX_DIR) $(LIBFT_DIR)

re: fclean all

bonusre: fclean bonus

.PHONY: all clean fclean re bonus mlx_build libft_build bonusre
