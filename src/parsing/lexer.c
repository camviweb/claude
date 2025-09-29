#include "../../include/minishell.h"

t_token	*create_token(t_token_type type, char *val)
{
	t_token	*new;

	new = malloc(sizeof(t_token));
	if (!new)
		return (NULL);
	new->type = type;
	new->val = ft_strdup(val);
	if (!new->val)
	{
		free(new);
		return (NULL);
	}
	new->next = NULL;
	return (new);
}

void	add_token(t_token *head, t_token *new)
{
	t_token	*current;

	if (!head)
	{
		head = new;
		return ;
	}
	current = head;
	while (current->next)
		current = current->next;
	current->next = new;
}

int	add_word(t_token *head, char **line)
{
	char	*word;
	int		len;
	t_token	*new;

	len = 0;
	while (*line && **line != ' ' && **line != '\t' && !is_special(*line))
	{
		(*line)++;
		len++;
	}
	(*line) -= len;
	word = ft_substr(*line, 0, len);
	new = create_token(CMD, word); // to adapt
	free(word);
	if (!new)
		return (0);
	add_token(head, new);
	(*line) += len;
	return (1);
}

int	add_special(t_token *head, char **line)
{
	t_token	*new;

	if (!ft_strncmp(*line, "<<", 2))
	{
		new = create_token(is_special(*line), "<<");
		(*line) += 2;
	}
	else if (!ft_strncmp(*line, ">>", 2))
	{
		new = create_token(is_special(*line), "<<");
		(*line) += 2;
	}
	else if (!ft_strncmp(*line, "<", 1))
	{
		new = create_token(is_special(*line), "<");
		(*line) += 1;
	}
	else if (!ft_strncmp(*line, ">", 1))
	{
		new = create_token(is_special(*line), ">");
		(*line) += 1;
	}
	else if (!ft_strncmp(*line, "|", 1))
	{
		new = create_token(is_special(*line), "|");
		(*line) += 1;
	}
	else
        return (0);
	if (!new)
		return (0);
	add_token(head, new);
	return (1);
}

int	lexer(t_token *head, char **line)
{
	while (**line)
	{
		printf("in while with %c\n", **line);
		while (*line && (**line == ' ' || **line == '\t'))
		{
			printf("space increment\n");
			(*line)++;
		}
		if (*line && is_special(*line) && !add_special(head, line))
		{
			printf("special increment");
			free_tokens(head);
			return (0);
		}
		else if (*line && !add_word(head, line))
		{
			printf("word increment");
			free_tokens(head);
			return (0);
		}
	}
	return (1);
}
