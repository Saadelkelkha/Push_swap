/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:56:20 by asoufi            #+#    #+#             */
/*   Updated: 2026/12/12 09:17:44 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void simple_sort(t_ps *ps)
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
		while (current)
		{
			if (current->index < min->index)
			{
				min = current;
				min_pos = pos;
			}
			pos++;
			current = current->next;
		}
		if (min_pos > ps->a.size / 2)
		{
			size = ps->a.size - min_pos;
			while (size-- > 0)
				op_rra(ps);
			op_pb(ps);
		}
		else
		{
			while (min_pos-- > 0)
				op_ra(ps);
			op_pb(ps);
		}
	}
	while (ps->b.size > 0)
		op_pa(ps);
}
int main(int argc, char **argv)
{
	t_ps *ps;
	// t_node *current;

	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (1);
	ps_init(ps);
	parse_args(argc, argv, ps);
	simple_sort(ps);
	// current = ps->a.top;
	// printf("###############STACK A\n");
	// while (current)
	// {
	// 	printf("%d, ", current->value);
	// 	current = current->next;
	// }
	// printf("\n");
	// printf("banch : %d\n", ps->stats.pa + ps->stats.pb + ps->stats.sa+ ps->stats.sb+ ps->stats.ss+ ps->stats.ra+ ps->stats.rb+ ps->stats.rr + ps->stats.rra+ ps->stats.rrb+ ps->stats.rrr);
	return (0);
}
