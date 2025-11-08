/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: Codex                                         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/24 00:00:00 by Codex             #+#    #+#             */
/*   Updated: 2025/01/24 00:00:00 by Codex            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "include/minishell.h"

int is_valid_var(char *c)
{
    int i;

    i = 1;
    if (!ft_isalpha((unsigned char)c[0]) || c[0] == '_')
        return (0);
    while (c[i])
    {
        if (ft_isalnum((unsigned char)c[i]) || c[i] == '_')
            i++;
        else
            return (0);
    }
    return (1);
}
