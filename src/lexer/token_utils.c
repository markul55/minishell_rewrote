/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex                                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 00:00:00 by Codex             #+#    #+#             */
/*   Updated: 2025/01/24 00:00:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

t_token *token_new(t_token_type type, const char *value)
{
    t_token *t;

    t = (t_token *)malloc(sizeof(t_token));
    if (!t)
        return (NULL);
    t->type = type;
    t->value = ft_strdup(value);
    return (t);
}

void    token_free(void *tokptr)
{
    t_token *t;

    t = (t_token *)tokptr;
    if (!t)
        return ;
    free(t->value);
    free(t);
}

char    **tokens_to_argv_words(t_list *tokens)
{
    size_t  count;
    size_t  idx;
    t_list  *cur;
    char    **argv;
    t_token *t;

    count = 0;
    cur = tokens;
    while (cur)
    {
        t = (t_token *)cur->content;
        if (t && t->type == T_WORD)
            count++;
        cur = cur->next;
    }
    argv = (char **)malloc(sizeof(char *) * (count + 1));
    if (!argv)
        return (NULL);
    idx = 0;
    cur = tokens;
    while (cur)
    {
        t = (t_token *)cur->content;
        if (t && t->type == T_WORD)
            argv[idx++] = ft_strdup(t->value);
        cur = cur->next;
    }
    argv[idx] = NULL;
    return (argv);
}

void    free_argv(char **argv)
{
    size_t  i;

    if (!argv)
        return ;
    i = 0;
    while (argv[i])
    {
        free(argv[i]);
        i++;
    }
    free(argv);
}
