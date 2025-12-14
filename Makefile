NAME        = cub3d
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

# Project directories
SRC_DIR     = src
OBJ_DIR     = obj
INC_DIR     = includes

# MLX42 directories
MLX_DIR         = MLX42
MLX_BUILD_DIR   = $(MLX_DIR)/build
MLX_INC         = $(MLX_DIR)/include
MLX_LIB         = $(MLX_BUILD_DIR)/libmlx42.a

# Libft directories
LIBFT_DIR       = libft_old
LIBFT_LIB       = $(LIBFT_DIR)/libft_ftpf_gnl.a

# Garbage collector include directory
GARBAGE_INC_DIR = $(LIBFT_DIR)/garbage_collector/inc

# Collect all .c files recursively
SRCS        = $(shell find $(SRC_DIR) -name '*.c')
OBJS        = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Linker flags
MLX_FLAGS   = $(MLX_LIB) -ldl -lglfw -pthread -lm
LIBFT_FLAGS = -L$(LIBFT_DIR) -lft_ftpf_gnl

all: $(MLX_LIB) libft_build $(NAME)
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


# Build libft
libft_build:
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR)

# Link the final executable
$(NAME): $(OBJS) $(MLX_LIB)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT_FLAGS) $(MLX_FLAGS) -o $(NAME)

# Compile .c -> .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) \
		-I$(INC_DIR) \
		-I$(MLX_INC) \
		-I$(LIBFT_DIR)/inc \
		-I$(GARBAGE_INC_DIR) \
		-c $< -o $@

# Remove object files
clean:
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) clean
	@rm -rf $(OBJ_DIR)

# Remove objects and binary
fclean: clean
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) fclean
	@rm -f $(NAME)
	# Uncomment if you want to remove MLX build as well:
	# @rm -rf $(MLX_DIR)


# Full rebuild
re: fclean all

.PHONY: all clean fclean re mlx_build libft_build
