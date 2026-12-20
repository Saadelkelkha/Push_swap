/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:55:53 by asoufi            #+#    #+#             */
/*   Updated: 2026/12/19 11:33:21 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	bit_count(int max_val)
{
	int	count;

	count = 0;
	while ((max_val >> count) > 0)
		count++;
	return (count);
}

static void	push_or_rotate(t_ps *ps, int i)
{
	int		j;
	int		new_size_a;
	t_node	*current;

	j = 0;
	new_size_a = ps->a.size;
	while (j < new_size_a)
	{
		current = ps->a.top;
		if ((((current->index >> i) & 1) == 0))
			op_pb(ps);
		else
			op_ra(ps);
		j++;
	}
}

static void	push_or_rotate_in_b(t_ps *ps, int i)
{
	int		stack_size_b;
	t_node	*current;

	stack_size_b = ps->b.size;
	if (i != 0)
	{
		while (stack_size_b > 0)
		{
			current = ps->b.top;
			if ((((current->index >> i) & 1) == 1))
				op_pa(ps);
			else
				op_rb(ps);
			stack_size_b--;
		}
	}
}

void	complex_sort(t_ps *ps)
{
	int		i;
	int		stack_size_a;

	if (ps->a.size <= 5)
		less_then_six(ps);
	else
	{
		i = 0;
		stack_size_a = ps->a.size;
		while (i < bit_count(stack_size_a - 1))
		{
			push_or_rotate(ps, i);
			push_or_rotate_in_b(ps, i);
			i++;
		}
		while (ps->b.size > 0)
			op_pa(ps);
	}
}
