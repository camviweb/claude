#include "../../include/minishell.h"

int	process_input(char *line)
{
	t_token	*tokens;

	if (!*line)
		return (1);
	printf("Line given: %s\n", line);
	add_history(line);
	tokens = lexer(line);
	if (!tokens)
    {
        printf("tokens undefined\n");
        return (0);
    }
	print_tokens(tokens);
	free_tokens(tokens);
	return (1);
}
