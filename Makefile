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
								builtin/cd_utils.c \
								builtin/cd.c \
								builtin/echo.c \
								builtin/env_utils.c \
								builtin/env.c \
								builtin/exec.c \
								builtin/exit.c \
								builtin/export_utils.c \
								builtin/export.c \
								builtin/print_export.c \
								builtin/pwd.c \
								builtin/unset.c \
								env/expand.c \
								env/getter.c \
								env/utils.c \
								execution/child.c \
								execution/executable.c \
								execution/heredoc.c \
								execution/pipeline.c \
								execution/redirection.c \
								execution/signals.c \
								execution/utils.c \
								parsing/append.c \
								parsing/argv.c \
								parsing/ast/ast_build.c \
								parsing/ast/ast_exec.c \
								parsing/ast/ast_parse.c \
								parsing/ast/ast_utils.c \
								parsing/command.c \
								parsing/input_utils.c \
								parsing/input.c \
								parsing/lexer_utils.c \
								parsing/lexer.c \
								parsing/parser.c \
								parsing/quote_utils.c \
								parsing/quote.c \
								parsing/redirection.c \
								parsing/token.c \
								parsing/utils.c \
								parsing/wildcard/wildcard_build.c \
								parsing/wildcard/wildcard_cmd.c \
								parsing/wildcard/wildcard_expand.c \
								parsing/wildcard/wildcard_match.c \
								parsing/wildcard/wildcard_scan.c \
								utils/cmp.c \
								utils/convert.c \
								utils/cpy.c \
								utils/error.c \
								utils/ft_is.c \
								utils/ft_split.c \
								utils/ft_strdup.c \
								utils/ft_strjoin.c \
								utils/ft_strlen.c \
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

test: test-functional test-signal test-valgrind

test-functional: $(NAME)
	@echo "[TEST] Running functional tests (output comparison)..."
	@chmod +x tests/functional.sh
	@bash tests/functional.sh; TEST_EXIT=$$?; \
	chmod +x tests/generate_html_report.sh; \
	bash tests/generate_html_report.sh; \
	echo "[INFO] Test reports available in test_results/"; \
	exit $$TEST_EXIT

test-signal: $(NAME)
	@echo "[TEST] Running signal handling tests (Ctrl-C, Ctrl-D)..."
	@chmod +x tests/signal_check.sh
	@bash tests/signal_check.sh

test-valgrind: $(NAME)
	@echo "[TEST] Running memory leak checks..."
	@chmod +x tests/memory_check.sh
	@bash tests/memory_check.sh

.PHONY: all clean fclean re test test-functional test-signal test-valgrind