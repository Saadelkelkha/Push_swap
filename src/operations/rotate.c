/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:16:52 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/01 11:16:52 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	rotate_up(t_stack *s)
{
	t_node	*top;

	if (!s || s->size < 2)
		return (0);
	top = stack_remove_top(s);
	if (!top)
		return (0);
	stack_add_bottom(s, top);
	return (1);
}

void	op_ra(t_ps *ps)
{
	if (!ps || !rotate_up(&ps->a))
		return ;
	ps->stats.ra++;
	if (ps->print_ops)
		ft_dprintf(1, "ra\n");
}

void	op_rb(t_ps *ps)
{
	if (!ps || !rotate_up(&ps->b))
		return ;
	ps->stats.rb++;
	if (ps->print_ops)
		ft_dprintf(1, "rb\n");
}

void	op_rr(t_ps *ps)
{
	int	ra_return;
	int	rb_return;

	if (!ps)
		return ;
	ra_return = rotate_up(&ps->a);
	rb_return = rotate_up(&ps->b);
	if (!ra_return && !rb_return)
		return ;
	ps->stats.rr++;
	if (ps->print_ops)
		ft_dprintf(1, "rr\n");
}
