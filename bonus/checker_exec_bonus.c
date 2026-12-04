/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_exec_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:07:22 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/02 10:07:22 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./checker_bonus.h"

int	is_valid_instruction(const char *line)
{
	if (!line)
		return (0);
	if (!ft_strncmp("sa\n", line, 4)
		|| !ft_strncmp("sb\n", line, 4)
		|| !ft_strncmp("ss\n", line, 4)
		|| !ft_strncmp("pa\n", line, 4)
		|| !ft_strncmp("pb\n", line, 4)
		|| !ft_strncmp("ra\n", line, 4)
		|| !ft_strncmp("rb\n", line, 4)
		|| !ft_strncmp("rr\n", line, 4)
		|| !ft_strncmp("rra\n", line, 5)
		|| !ft_strncmp("rrb\n", line, 5)
		|| !ft_strncmp("rrr\n", line, 5))
		return (1);
	return (0);
}

int	exec_instruction(t_ps *ps, const char *line)
{
	if (!ps || !line || !is_valid_instruction(line))
		return (0);
	if (!ft_strncmp("sa\n", line, 4))
		return (op_sa(ps), 1);
	if (!ft_strncmp("sb\n", line, 4))
		return (op_sb(ps), 1);
	if (!ft_strncmp("ss\n", line, 4))
		return (op_ss(ps), 1);
	if (!ft_strncmp("pa\n", line, 4))
		return (op_pa(ps), 1);
	if (!ft_strncmp("pb\n", line, 4))
		return (op_pb(ps), 1);
	if (!ft_strncmp("ra\n", line, 4))
		return (op_ra(ps), 1);
	if (!ft_strncmp("rb\n", line, 4))
		return (op_rb(ps), 1);
	if (!ft_strncmp("rr\n", line, 4))
		return (op_rr(ps), 1);
	if (!ft_strncmp("rra\n", line, 5))
		return (op_rra(ps), 1);
	if (!ft_strncmp("rrb\n", line, 5))
		return (op_rrb(ps), 1);
	if (!ft_strncmp("rrr\n", line, 5))
		return (op_rrr(ps), 1);
	return (0);
}

int	checker_is_sorted(t_stack *a)
{
	t_node	*node;

	if (!a)
		return (0);
	if (a->size < 2)
		return (1);
	node = a->top;
	while (node && node->next)
	{
		if (node->value > node->next->value)
			return (0);
		node = node->next;
	}
	return (1);
}
