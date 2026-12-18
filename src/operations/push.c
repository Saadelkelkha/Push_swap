/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:30:58 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/01 10:30:58 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	push_top(t_stack *from, t_stack *to)
{
	t_node	*top;

	if (!from || !to || !from->top)
		return (0);
	top = stack_remove_top(from);
	if (!top)
		return (0);
	stack_add_top(to, top);
	return (1);
}

void	op_pa(t_ps *ps)
{
	if (!ps || !push_top(&ps->b, &ps->a))
		return ;
	ps->stats.pa++;
	if (ps->print_ops)
		ft_dprintf(1, "pa\n");
}

void	op_pb(t_ps *ps)
{
	if (!ps || !push_top(&ps->a, &ps->b))
		return ;
	ps->stats.pb++;
	if (ps->print_ops)
		ft_dprintf(1, "pb\n");
}
