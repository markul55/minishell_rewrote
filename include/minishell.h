/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkozlows <wiktor292929@gmail.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/04 01:06:13 by wkozlows          #+#    #+#             */
/*   Updated: 2025/09/14 17:38:32 by wkozlows         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <errno.h>
# include <stdbool.h>
# include <ctype.h>
# include <limits.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>

/* === libft === */
# include "libft/libft.h"   /* wymagane: t_list, ft_* funkcje */

/* === Env list key=value === */
typedef struct s_env {
    char          *key;
    char          *val;
    struct s_env  *next;
}   t_env;

typedef struct s_sh {
    t_env *env;         // lista zmiennych środowiskowych
    int    last_status; // ostatni kod wyjścia ($?)
    int    interactive; // np. 1 = włączony prompt, 0 = off
}   t_sh;

/* === Token types === */
typedef enum e_token_type
{
    T_WORD,       /* słowo / argument */
    T_PIPE,       /* | */
    T_REDIR_IN,   /* < */
    T_REDIR_OUT,  /* > */
    T_APPEND,     /* >> */
    T_HEREDOC     /* << */
}   t_token_type;

/* === Token === */
typedef struct s_token
{
    t_token_type type;
    char         *value; /* dla operatorów to np. ">>", "<", itp. */
}   t_token;

/* === ASCII art intro === */
void    print_intro(void);

/* === Readline helpers === */
char    *generate_prompt(void);
char    *_ft_readline(void);

/* === Signal handling === */
extern volatile sig_atomic_t g_signal;
void    sigint_handler(int signo);
void    install_parent_signals(void);

/* === Builtins === */
void    cmd_pwd(void);
int     cmd_echo(char **argv);
int     cmd_exit(void);

/* === Utils === */
int     skipspace(const char *text, int i);
int     ft_isspace(int c);

/* === Tokens / Lexer === */
t_token *token_new(t_token_type type, const char *value);
void    token_free(void *tokptr);
t_list  *tokenize(const char *line);
char  **tokens_to_argv_words(t_list *tokens);
void    free_argv(char **argv);

/* === Parser helpers === */
int     is_valid_var(char *c);

/* === Executor === */
char    *find_executable(const char *cmd);
int     run_external(char **argv);
int     exec_simple_command(t_list *tokens);


#endif
