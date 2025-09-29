#include "../../include/minishell.h"

int is_special(char *str)
{
    if (!ft_strncmp(str, "<<", 2))
        return (HEREDOC);
    else if (!ft_strncmp(str, ">>", 2))
        return (APPEND);
    else if (!ft_strncmp(str, "<", 1))
        return (INPUT);
    else if (!ft_strncmp(str, ">", 1))
        return (OUTPUT);
    else if (!ft_strncmp(str, "|", 1))
        return (PIPE);
    return (0);
}

void print_tokens(t_token *head)
{
    t_token *tmp;

    tmp = head;
    while (tmp)
    {
        printf("val = %s, type = %d\n", tmp->val, tmp->type);
        tmp = tmp->next;
    }
}

void free_tokens(t_token *head)
{
    t_token *tmp;

    while (head)
    {
        tmp = head->next;
        free(head->val);
        free(head);
        head = tmp;
    }
}
