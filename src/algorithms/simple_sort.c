/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:56:20 by asoufi            #+#    #+#             */
/*   Updated: 2026/12/19 11:59:03 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

int	found_min_or_max(t_stack *stack, int min_or_max)
{
	t_node	*current;
	t_node	*value;
	int		value_pos;
	int		pos;

	if (!stack || !stack->top)
		return (0);
	current = stack->top;
	value = current;
	value_pos = 0;
	pos = 0;
	while (current)
	{
		if ((min_or_max == 0 && current->index < value->index)
			|| (min_or_max == 1 && current->index > value->index))
		{
			value = current;
			value_pos = pos;
		}
		pos++;
		current = current->next;
	}
	return (value_pos);
}

static void	found_pos_and_push(t_ps *ps, int element_pos)
{
	int	rra_to_top;

	if (element_pos > ps->a.size / 2)
	{
		rra_to_top = ps->a.size - element_pos;
		while (rra_to_top-- > 0)
			op_rra(ps);
		op_pb(ps);
	}
	else
	{
		while (element_pos-- > 0)
			op_ra(ps);
		op_pb(ps);
	}
}

void	selection_sort(t_ps *ps)
{
	int		min_pos;

	coordinate_compression(&ps->a);
	while (ps->a.size > 0)
	{
		if (ps->a.size == 2)
		{
			if (!is_sorted(&ps->a))
				op_sa(ps);
			break ;
		}
		min_pos = found_min_or_max(&ps->a, 0);
		found_pos_and_push(ps, min_pos);
	}
	while (ps->b.size > 0)
		op_pa(ps);
}

void	simple_sort(t_ps *ps)
{
	less_then_six(ps);
}
