NAME	=minishell

INCD	=include
SRCD	=src/
OBJD	=obj/

CFLAGS	=-Wall -Wextra -Werror

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
    # macOS
    RLFLAG = -L/opt/homebrew/opt/readline/lib -I/opt/homebrew/opt/readline/include -lreadline
else
    # Linux
    RLFLAG = -lreadline
endif

SRC		=$(addprefix $(SRCD), main.c \
								env/utils.c \
								execution/child.c \
								execution/executable.c \
								execution/pipeline.c \
								execution/utils.c \
								parsing/argv.c \
								parsing/command.c \
								parsing/input.c \
								parsing/lexer.c \
								parsing/parser.c \
								parsing/redirection.c \
								parsing/token.c \
								parsing/utils.c \
								utils/ft_split.c \
								utils/ft_strdup.c \
								utils/ft_strjoin.c \
								utils/ft_strlen.c \
								utils/ft_strncmp.c \
								utils/ft_substr.c \
								)

OBJ		= $(patsubst $(SRCD)%.c, $(OBJD)%.o, $(SRC))

all: $(NAME)

$(NAME): $(OBJ)
	@echo "[CREATING] $(NAME)"
	@cc $^ $(RLFLAG) -o $@

$(OBJD)%.o: $(SRCD)%.c
	@mkdir -p $(@D)
	@echo "[COMPILING] $(notdir $<)"
	@cc $(CFLAGS) -I$(INCD) $(if $(findstring Darwin,$(UNAME_S)),-I/opt/homebrew/opt/readline/include,) -c $< -o $@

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

test: $(NAME)
	@bash tests/run.sh

.PHONY: all clean fclean re test