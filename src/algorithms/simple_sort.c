/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoufi <asoufi@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-05 11:56:20 by asoufi            #+#    #+#             */
/*   Updated: 2026-12-05 11:56:20 by asoufi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../../include/push_swap.h"

int	found_min_or_max(t_stack stack, int min_or_max)
{
	t_node	*current;
	t_node	*value;
	int		value_pos;
	int		pos;

	current = stack.top;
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

static void found_pos_and_push(t_ps *ps, int element_pos)
{
	int	rra_to_top;

	if(element_pos > ps->a.size / 2)
		{
			rra_to_top = ps->a.size - element_pos;
			while (rra_to_top-- > 0)
				op_rra(ps);
			op_pb(ps);
		}else
		{
			while (element_pos-- > 0)
				op_ra(ps);
			op_pb(ps);
		}
}

void simple_sort(t_ps *ps)
{
	int		min_pos;

	coordinate_compression(&ps->a);
	while (ps->a.size > 0)
	{
		min_pos = found_min_or_max(ps->a, 0);
		found_pos_and_push(ps, min_pos);
	}
	while (ps->b.size > 0)
		op_pa(ps);
}

int main(int argc, char **argv)
{
	t_ps *ps;
	t_node *current;

	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (1);
	ps_init(ps);
	parse_args(argc, argv, ps);
	simple_sort(ps);
	current = ps->a.top;
	printf("\n");
	while (current)
	{
		printf("%d, ", current->value);
		current = current->next;
	}
	return (0);
}
