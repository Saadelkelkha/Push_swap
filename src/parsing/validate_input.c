/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_input.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:27:06 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/11/29 11:27:06 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

int	validate_duplicates(t_stack *a)
{
	t_node	*next_node;
	t_node	*node;

	if (!a)
		return (0);
	node = a->top;
	while (node)
	{
		next_node = node->next;
		while (next_node)
		{
			if (next_node->value == node->value)
				return (0);
			next_node = next_node->next;
		}
		node = node->next;
	}
	return (1);
}

int	validate_input(t_stack *a)
{
	if (!a || !a->top)
		return (0);
	return (validate_duplicates(a));
}
