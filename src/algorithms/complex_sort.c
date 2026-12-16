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


static int bit_count(int stack_size)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (i < 8)
	{
		if ((stack_size >> i) & 1)
			count = i + 1;
		i++;
	}
	return (count);
}

static void push_or_rotate(t_ps *ps, t_node *current, int i)
{
	if (((current->index >> i) & 1 == 0))
		op_pb(ps);
	else
		op_ra(ps);
}

void complex_sort(t_ps *ps)
{
	t_node *current;
	int	i;
	int	j;
	int stack_size;
	int	bit_size;

	current = ps->a.top;
	i = 0;
	j = 0;
	stack_size = ps->a.size;
	coordinate_compression(&ps->a);
	bit_size = bit_count(stack_size);
	while (i < bit_count(stack_size))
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

int	main (int argc, char **argv)
{
	t_ps *ps;
	t_node *current;

	i = 0;
	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (1);
	ps_init(ps);
	parse_args(argc, argv, ps);
	current = ps->a.top;
	coordinate_compression(&ps->a);
	complex_sort(ps);
	return (0);
}
