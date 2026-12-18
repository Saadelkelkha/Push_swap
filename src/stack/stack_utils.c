/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 10:13:01 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/11/30 10:13:01 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

int	is_sorted(t_stack *stack)
{
	t_node	*curr;

	if (!stack || !stack->top)
		return (1);
	curr = stack->top;
	while (curr->next)
	{
		if (curr->value > curr->next->value)
			return (0);
		curr = curr->next;
	}
	return (1);
}

t_node	*stack_remove_top(t_stack *stack)
{
	t_node	*top;

	if (!stack || !stack->top)
		return (NULL);
	top = stack->top;
	stack->top = top->next;
	if (stack->top)
		stack->top->prev = NULL;
	else
		stack->bottom = NULL;
	top->next = NULL;
	top->prev = NULL;
	stack->size -= 1;
	return (top);
}

t_node	*stack_remove_bottom(t_stack *stack)
{
	t_node	*bottom;

	if (!stack || !stack->bottom)
		return (NULL);
	bottom = stack->bottom;
	stack->bottom = bottom->prev;
	if (stack->bottom)
		stack->bottom->next = NULL;
	else
		stack->top = NULL;
	bottom->next = NULL;
	bottom->prev = NULL;
	stack->size -= 1;
	return (bottom);
}

t_node	*stack_get_at(t_stack *stack, int position)
{
	t_node	*node;
	int		i;

	if (!stack || position < 0 || position >= stack->size)
		return (NULL);
	node = stack->top;
	i = 0;
	while (i < position)
	{
		node = node->next;
		i++;
	}
	return (node);
}
