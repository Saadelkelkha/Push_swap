/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:55:53 by asoufi            #+#    #+#             */
/*   Updated: 2026/12/14 11:15:14 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	get_how_much_byte(int value)
{
	int	i;
	int	n;

	i = 0;
	n = 1;
	while (value >= n)
	{
		i++;
		n *= 2;
	}
	return (i);
}

int	get_bit_value(int i, int value)
{
	int	j;
	int	n;

	j = get_how_much_byte(value);
	if (j == i)
		return (1);
	else if (j < i)
		return (0);
	else
	{
		n = 1;
		while (value >= n)
			n *= 2;
		return (get_bit_value(i, value - (n / 2)));
	}
}

void	push_or_rotate(t_ps *ps, int i)
{
	int	size;
	int	j;

	j = 0;
	size = ps->a.size;
	while (j < size)
	{
		if (!get_bit_value(i, ps->a.top->index))
			op_pb(ps);
		else
			op_ra(ps);
		j++;
	}
}

void	complex_sort(t_ps *ps)
{
	int		nb_bits;
	int		i;
	t_node	*current;
	t_node	*next;

	coordinate_compression(&ps->a);
	i = 1;
	nb_bits = get_how_much_byte(ps->a.size - 1);
	while (i <= nb_bits)
	{
		push_or_rotate(ps, i);
		while (ps->b.size)
			op_pa(ps);
		i++;
	}
}

#include <stdio.h>
int	main (int argc, char **argv)
{
	t_ps *ps;
	t_node *current;

	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (1);
	ps_init(ps);
	parse_args(argc, argv, ps);
	complex_sort(ps);
	current = ps->a.top;
	printf("###############STACK A\n");
	while (current)
	{
		printf("%d, ", current->value);
		current = current->next;
	}
	printf("\n");
	printf("banch : %d", ps->stats.pa + ps->stats.pb + ps->stats.sa+ ps->stats.sb+ ps->stats.ss+ ps->stats.ra+ ps->stats.rb+ ps->stats.rr + ps->stats.rra+ ps->stats.rrb+ ps->stats.rrr);
	return (0);
}
