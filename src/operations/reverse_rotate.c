/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:28:10 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/01 11:28:10 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	rotate_down(t_stack *s)
{
	t_node	*bottom;

	if (!s || s->size < 2)
		return (0);
	bottom = stack_remove_bottom(s);
	if (!bottom)
		return (0);
	stack_add_top(s, bottom);
	return (1);
}

void	op_rra(t_ps *ps)
{
	if (!ps || !rotate_down(&ps->a))
		return ;
	ps->stats.rra++;
	if (ps->print_ops)
		ft_dprintf(1, "rra\n");
}

void	op_rrb(t_ps *ps)
{
	if (!ps || !rotate_down(&ps->b))
		return ;
	ps->stats.rrb++;
	if (ps->print_ops)
		ft_dprintf(1, "rrb\n");
}

void	op_rrr(t_ps *ps)
{
	int	rra_return;
	int	rrb_return;

	if (!ps)
		return ;
	rra_return = rotate_down(&ps->a);
	rrb_return = rotate_down(&ps->b);
	if (!rra_return && !rrb_return)
		return ;
	ps->stats.rrr++;
	if (ps->print_ops)
		ft_dprintf(1, "rrr\n");
}
