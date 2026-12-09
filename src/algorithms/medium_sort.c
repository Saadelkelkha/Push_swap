/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoufi <asoufi@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-05 11:56:14 by asoufi            #+#    #+#             */
/*   Updated: 2026-12-05 11:56:14 by asoufi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../../include/push_swap.h"

void medium_sort(t_ps *ps)
{
	t_node	*current;
	t_node	*min;
	int		min_pos;
	int		size;
	int		pos;

	coordinate_compression(&ps->a);
	while (ps->a.size > 0)
	{
		current = ps->a.top;
		min = current;
		min_pos = 0;
		pos = 0;
		while (current->next)
		{
			if (current->index < min->index)
			{
				min = current;
				min_pos = pos;
			}
			pos++;
			current = current->next;
		}
		if(min_pos > ps->a.size / 2)
		{
			size = ps->a.size - min_pos;
			while (size-- > 0)
				op_rra(ps);
			op_pb(ps);
		}else
		{
			while (size-- > 0)
				op_ra(ps);
			op_pb(ps);
		}
		op_pb(ps);
	}
	while (ps->b.size > 0)
		op_pa(ps);
}
