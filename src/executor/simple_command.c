/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_command.c                                  :+:      :+:    :+:     */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex                                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 00:00:00 by Codex             #+#    #+#             */
/*   Updated: 2025/01/24 00:00:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

static int  is_builtin(const char *candidate, const char *name)
{
    size_t  len;

    if (!candidate || !name)
        return (0);
    len = ft_strlen(name);
    return (ft_strncmp(candidate, name, len) == 0 && ft_strlen(candidate) == len);
}

static int  exec_builtin(char **argv)
{
    if (is_builtin(argv[0], "pwd"))
    {
        cmd_pwd();
        return (0);
    }
    if (is_builtin(argv[0], "echo"))
        return (cmd_echo(argv));
    if (is_builtin(argv[0], "exit"))
        cmd_exit();
    return (-1);
}

int exec_simple_command(t_list *tokens)
{
    char    **argv;
    int     status;
    int     builtin_status;

    argv = tokens_to_argv_words(tokens);
    if (!argv || !argv[0])
    {
        free_argv(argv);
        return (0);
    }
    builtin_status = exec_builtin(argv);
    if (builtin_status >= 0)
    {
        free_argv(argv);
        return (builtin_status);
    }
    status = run_external(argv);
    free_argv(argv);
    return (status);
}
