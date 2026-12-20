/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:05:04 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/19 11:27:33 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/push_swap.h"

void	less_then_six(t_ps *ps)
{
	if (ps->a.size == 3)
	{
		while (!is_sorted(&ps->a))
		{
			if (ps->a.top->index > ps->a.top->next->index)
				op_sa(ps);
			else
				op_rra(ps);
		}
	}
	else
		selection_sort(ps);
}

static void	run_sort(t_ps *ps)
{
	if (ps->a.size == 2)
		op_sa(ps);
	else
	{
		if (!ft_strncmp(ps->strategy, "--simple", 9))
			simple_sort(ps);
		else if (!ft_strncmp(ps->strategy, "--medium", 9))
			medium_sort(ps);
		else if (!ft_strncmp(ps->strategy, "--complex", 10))
			complex_sort(ps);
		else
			adaptive_sort(ps);
	}
}

int	main(int argc, char **argv)
{
	t_ps	ps;

	if (argc == 1)
		return (0);
	ps_init(&ps);
	if (!parse_args(argc, argv, &ps))
		return (error_cleanup(&ps), 1);
	if (!ps.a.size)
		return (0);
	if (!validate_input(&ps.a))
		return (error_cleanup(&ps), 1);
	ps.disorder = calculate_disorder(&ps.a);
	coordinate_compression(&ps.a);
	if (!is_sorted(&ps.a))
		run_sort(&ps);
	if (ps.bench)
		print_benchmark(&ps);
	free_stacks(&ps);
	return (0);
}
