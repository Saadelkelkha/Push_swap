/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 10:45:28 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/01 10:45:28 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	swap_top(t_stack *s)
{
	int	value_f;
	int	index_f;

	if (!s || s->size < 2)
		return (0);
	value_f = s->top->value;
	index_f = s->top->index;
	s->top->value = s->top->next->value;
	s->top->index = s->top->next->index;
	s->top->next->value = value_f;
	s->top->next->index = index_f;
	return (1);
}

void	op_sa(t_ps *ps)
{
	if (!ps || !swap_top(&ps->a))
		return ;
	ps->stats.sa++;
	if (ps->print_ops)
		ft_dprintf(1, "sa\n");
}

void	op_sb(t_ps *ps)
{
	if (!ps || !swap_top(&ps->b))
		return ;
	ps->stats.sb++;
	if (ps->print_ops)
		ft_dprintf(1, "sb\n");
}

void	op_ss(t_ps *ps)
{
	int	sa_return;
	int	sb_return;

	if (!ps)
		return ;
	sa_return = swap_top(&ps->a);
	sb_return = swap_top(&ps->b);
	if (!sa_return && !sb_return)
		return ;
	ps->stats.ss++;
	if (ps->print_ops)
		ft_dprintf(1, "ss\n");
}
