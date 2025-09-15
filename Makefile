NAME	=minishell

INCD	=include
SRCD	=src/
OBJD	=obj

CFLAGS	=-Wall -Wextra -Werror
RLFLAG	=-lreadline

SRC		=$(addprefix $(SRCD), main.c \
								utils.c \
								)

OBJ		= $(patsubst $(SRCD)%.c, $(OBJD)/%.o, $(SRC))

all: $(NAME)

$(NAME): $(OBJ)
	@echo "[CREATING] $(NAME)"
	@cc $(RLFLAG) $^ -o $@

$(OBJD)/%.o: $(SRCD)%.c | $(OBJD)
	@echo "[COMPILING] $(notdir $<)"
	@cc $(CFLAGS) -I$(INCD) -c $< -o $@

$(OBJD):
	mkdir -p $(OBJD)

clean:
	@if [ -d $(OBJD) ]; then \
		echo "[CLEANING] object files"; \
		rm -rf $(OBJD); \
	else \
		echo "[INFO] $(OBJD) dir already cleaned"; \
	fi

fclean: clean
	@if [ -f $(NAME) ]; then \
		echo "[CLEANING] $(NAME) program"; \
		rm -f $(NAME); \
	else \
		echo "[INFO] $(NAME) prog already cleaned"; \
	fi

re: fclean all

.PHONY: all, clean, fclean, re