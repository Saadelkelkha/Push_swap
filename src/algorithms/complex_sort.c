/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoufi <asoufi@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-05 11:55:53 by asoufi            #+#    #+#             */
/*   Updated: 2026-12-05 11:55:53 by asoufi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../../include/push_swap.h"


static int bit_count(int max_val)
{
	int	count;

	count = 0;
	while ((max_val >> count) > 0)
		count++;
	return (count);
}

static void push_or_rotate(t_ps *ps, t_node *current, int i)
{
	if ((((current->index >> i) & 1) == 0))
		op_pb(ps);
	else
		op_ra(ps);
}

void complex_sort(t_ps *ps)
{
	t_node *current;
	int		i;
	int		j;
	int 	stack_size;

	i = 0;
	stack_size = ps->a.size;
	coordinate_compression(&ps->a);
	while (i < bit_count(stack_size - 1))
	{
		j = 0;
		while (j < stack_size)
		{
			current = ps->a.top;
			push_or_rotate(ps, current, i);
			j++;
		}
		while (ps->b.size > 0)
			op_pa(ps);
		i++;
	}
}
