/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_read_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 09:33:49 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/02 09:33:49 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./checker_bonus.h"

int	read_instructions(t_list **lines)
{
	char	*line;
	t_list	*new_node;

	line = get_next_line(0);
	*lines = NULL;
	while (line)
	{
		new_node = ft_lstnew(line);
		if (!new_node)
			return (free(line), free_lines(*lines), *lines = NULL, 0);
		ft_lstadd_back(lines, new_node);
		line = get_next_line(0);
	}
	return (1);
}

void	free_lines(t_list *lines)
{
	ft_lstclear(&lines, free);
}
