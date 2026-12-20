/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:57:20 by asoufi            #+#    #+#             */
/*   Updated: 2026/12/19 12:38:21 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

int	get_total_operations(t_stats *stats)
{
	if (!stats)
		return (0);
	return (stats->pa + stats->pb + stats->ra
		+ stats->rb + stats->rr + stats->rra
		+ stats->rrb + stats->rrr + stats->sa
		+ stats->sb + stats->ss);
}

static void	print_strategy(t_ps ps)
{
	if (!ft_strncmp(ps.strategy, "--simple", 9))
		ft_dprintf(2, "[bench] strategy:  %s\n", "Simple / O(n²)");
	else if (!ft_strncmp(ps.strategy, "--medium", 9))
		ft_dprintf(2, "[bench] strategy:  %s\n", "Medium / O(n√n)");
	else if (!ft_strncmp(ps.strategy, "--complex", 10))
		ft_dprintf(2, "[bench] strategy:  %s\n", "Complex / O(n log n)");
	else
	{
		ft_dprintf(2, "[bench] strategy:  %s", "Adaptive / ");
		if (ps.disorder < 0.2)
			ft_dprintf(2, "O(n²)\n");
		else if (ps.disorder < 0.5)
			ft_dprintf(2, "O(n√n)\n");
		else
			ft_dprintf(2, "O(n log n)\n");
	}
}

static void	print_disorder(double disorder)
{
	int	integer_part;
	int	decimal_part;

	disorder *= 100;
	integer_part = (int)disorder;
	decimal_part = (int)(disorder * 10000);
	decimal_part = decimal_part % 10000;
	decimal_part = decimal_part / 100;
	ft_dprintf(2, "[bench] disorder:  ");
	if (integer_part < 10)
		ft_dprintf(2, "0");
	ft_dprintf(2, "%d.", integer_part);
	if (decimal_part < 10)
		ft_dprintf(2, "0");
	ft_dprintf(2, "%d%%\n", decimal_part);
}

void	print_benchmark(t_ps *ps)
{
	int	total_ops;

	if (!ps || !ps->bench)
		return ;
	total_ops = get_total_operations(&ps->stats);
	print_disorder(ps->disorder);
	print_strategy(*ps);
	ft_dprintf(2, "[bench] total_ops:  %d\n", total_ops);
	ft_dprintf(2,
		"[bench] sa:  %d  sb:  %d  ss:  %d  pa:  %d  pb:  %d\n",
		ps->stats.sa, ps->stats.sb, ps->stats.ss, ps->stats.pa, ps->stats.pb);
	ft_dprintf(2,
		"[bench] ra:  %d  rb:  %d  rr:  %d  rra:  %d  rrb:  %d  rrr:  %d\n",
		ps->stats.ra, ps->stats.rb, ps->stats.rr, ps->stats.rra,
		ps->stats.rrb, ps->stats.rrr);
}
