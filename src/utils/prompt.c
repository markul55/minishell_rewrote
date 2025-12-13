/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex                                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 00:00:00 by Codex             #+#    #+#             */
/*   Updated: 2025/01/24 00:00:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

static char *prompt_suffix(void)
{
    return (" $piwkomuszla$> ");
}

char    *generate_prompt(void)
{
    char    path[PATH_MAX];

    if (!getcwd(path, sizeof(path)))
    {
        perror("getcwd");
        return (ft_strdup("$> "));
    }
    return (ft_strjoin(path, prompt_suffix()));
}

char    *_ft_readline(void)
{
    char    *prompt;
    char    *line;

    prompt = generate_prompt();
    if (!prompt)
        return (NULL);
    line = readline(prompt);
    free(prompt);
    return (line);
}
