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
    int     next;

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
            next = read_word(line, i, &word);
            if (next < 0)
            {
                ft_lstclear(&tokens, token_free);
                return (NULL);
            }
            ft_lstadd_back(&tokens, ft_lstnew(token_new(T_WORD, word)));
            free(word);
            i = next;
        }
    }
    return (tokens);
}
