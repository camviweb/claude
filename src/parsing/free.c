#include "../../include/minishell.h"

t_token *free_tokens(t_token *head)
{
    t_token *tmp;

    while (head)
    {
        tmp = head->next;
        free(head->val);
        free(head);
        head = tmp;
    }
    return (NULL);
}
