NAME        = cub3d
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

SRC_DIR     = src
OBJ_DIR     = obj
INC_DIR     = includes
MLX_DIR     = mlx
LIBFT_DIR   = libft_old

SRCS        = $(wildcard $(SRC_DIR)/*.c)
OBJS        = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

MLX         = $(MLX_DIR)/libmlx.a
LIBFT       = $(LIBFT_DIR)/libft_ftpf_gnl.a
MLX_FLAGS   = -L$(MLX_DIR) -lmlx -lXext -lX11 -lm
LIBFT_FLAGS = -L$(LIBFT_DIR) -lft_ftpf_gnl

all: mlx_build libft_build $(NAME)
	@echo "Build Complete"
	@echo "run with ./cub3d <map filepath>"

# 	Fire Font-s is nice for printing i guess.


mlx_build:
	@$(MAKE) --no-print-directory -C $(MLX_DIR) > /dev/null 2>&1

libft_build:
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) > /dev/null 2>&1

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LIBFT_FLAGS) $(MLX_FLAGS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@$(CC) $(CFLAGS) -I$(INC_DIR) -I$(MLX_DIR) -I$(LIBFT_DIR)/inc -c $< -o $@

$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

clean:
	@$(MAKE) --no-print-directory -C $(MLX_DIR) clean > /dev/null 2>&1
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) clean > /dev/null 2>&1
	@rm -rf $(OBJ_DIR)

fclean: clean
	@$(MAKE) --no-print-directory -C $(LIBFT_DIR) fclean > /dev/null 2>&1
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re mlx_build libft_build