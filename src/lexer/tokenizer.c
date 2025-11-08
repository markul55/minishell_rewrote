/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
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

static int  append_piece(char **buf, const char *piece)
{
    char    *joined;

    if (!*buf)
        *buf = ft_strdup(piece);
    else
    {
        joined = ft_strjoin(*buf, piece);
        free(*buf);
        *buf = joined;
    }
    return (*buf ? 0 : -1);
}

static int  read_quoted(const char *s, int i, char quote, char **buf)
{
    int     start;
    char    *piece;

    start = ++i;
    while (s[i] && s[i] != quote)
        i++;
    if (!s[i])
    {
        fprintf(stderr, "minishell: unclosed quote\n");
        return (-1);
    }
    piece = ft_substr(s, start, (size_t)(i - start));
    if (!piece || append_piece(buf, piece) < 0)
    {
        free(piece);
        return (-1);
    }
    free(piece);
    return (i + 1);
}

static int  read_word(const char *s, int i, char **out)
{
    char    *buf;
    char    *piece;
    int     start;

    buf = NULL;
    while (s[i] && !ft_isspace((unsigned char)s[i]) && !ft_strchr("|<>", s[i]))
    {
        if (s[i] == '\'' || s[i] == '\"')
        {
            i = read_quoted(s, i, s[i], &buf);
            if (i < 0)
            {
                free(buf);
                return (-1);
            }
        }
        else
        {
            start = i;
            while (s[i] && !ft_isspace((unsigned char)s[i])
                && !ft_strchr("|<>", s[i]) && s[i] != '\'' && s[i] != '\"')
                i++;
            piece = ft_substr(s, start, (size_t)(i - start));
            if (!piece || append_piece(&buf, piece) < 0)
            {
                free(piece);
                free(buf);
                return (-1);
            }
            free(piece);
        }
    }
    *out = (buf ? buf : ft_strdup(""));
    return (i);
}

t_list  *tokenize(const char *line)
{
    t_list  *tokens;
    char    *word;
    int     i;
    int     ni;

    tokens = NULL;
    if (!line)
        return (NULL);
    i = 0;
    while (line[i])
    {
        i = skipspace(line, i);
        if (!line[i])
            break ;
        if (line[i] == '|')
        {
            ft_lstadd_back(&tokens, ft_lstnew(token_new(T_PIPE, "|")));
            i++;
        }
        else if (line[i] == '>' && line[i + 1] == '>')
        {
            ft_lstadd_back(&tokens, ft_lstnew(token_new(T_APPEND, ">>")));
            i += 2;
        }
        else if (line[i] == '>')
        {
            ft_lstadd_back(&tokens, ft_lstnew(token_new(T_REDIR_OUT, ">")));
            i++;
        }
        else if (line[i] == '<' && line[i + 1] == '<')
        {
            ft_lstadd_back(&tokens, ft_lstnew(token_new(T_HEREDOC, "<<")));
            i += 2;
        }
        else if (line[i] == '<')
        {
            ft_lstadd_back(&tokens, ft_lstnew(token_new(T_REDIR_IN, "<")));
            i++;
        }
        else
        {
            word = NULL;
            ni = read_word(line, i, &word);
            if (ni < 0)
            {
                ft_lstclear(&tokens, token_free);
                return (NULL);
            }
            ft_lstadd_back(&tokens, ft_lstnew(token_new(T_WORD, word)));
            free(word);
            i = ni;
            continue ;
        }
    }
    return (tokens);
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
