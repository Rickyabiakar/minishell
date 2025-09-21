/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rabi-aka <rabi-aka@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/20 20:14:15 by rabi-aka          #+#    #+#             */
/*   Updated: 2025/09/20 20:14:28 by rabi-aka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	count_tokens(const char *line)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (line[i])
	{
		if (ft_isspace(line[i]))
			i++;
		else if (ft_is_operator(line[i]))
		{
			skip_operator(line, &i);
			count++;
		}
		else
		{
			skip_word(line, &i);
			count++;
		}
	}
	return (count);
}

int	lex_line(t_shell *shell, const char *line)
{
	int	token_count;

	token_count = count_tokens(line);
	shell->num_tokens = token_count;
	shell->tokens = malloc(sizeof(t_token) * (token_count + 1));
	if (!shell->tokens)
		return (ERR_MEMORY);
	if (tokenize_all(shell, line))
	{
		free_tokens(shell->tokens);
		return (ERR_MEMORY);
	}
	return (ERR_NONE);
}
