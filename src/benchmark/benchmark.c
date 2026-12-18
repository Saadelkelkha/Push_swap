/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   benchmark.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoufi <asoufi@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-05 11:57:20 by asoufi            #+#    #+#             */
/*   Updated: 2026-12-05 11:57:20 by asoufi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../../include/push_swap.h"

int get_total_operations(t_stats *stats)
{
	if (!stats)
		return (0);
	return(stats->pa + stats->pb + stats->ra +
		stats->rb + stats->rr + stats->rra +
		stats->rrb + stats->rrr + stats->sa +
		stats->sb + stats->ss);
}

static void	print_disorder(double disorder)
{
	int	integer_part;
	int	decimal_part;

	integer_part = (int)disorder;// 10.01
	decimal_part = (disorder * 100 + 0.0000001) - (integer_part * 100);
	ft_dprintf(2, "[bench] Disorder: ");
	if (integer_part < 10)
		ft_dprintf(2, "0");
	ft_dprintf(2, "%d.", integer_part);
	if (decimal_part < 10)
		ft_dprintf(2, "0");
	ft_dprintf(2, "%d%%\n", decimal_part);
}

void print_benchmark(t_ps *ps)
{
	int total_ops;
	int disorder_percent;

	if (!ps || !ps->bench)
		return ;
	total_ops = get_total_operations(&ps->stats);
	disorder_percent = (int)(ps->disorder * 100);
	ft_dprintf(2, "[bench] Strategy: %s\n",
		get_strategy_name(ps->strategy));
	print_disorder(ps->disorder);
	ft_dprintf(2, "[bench] Total operations: %d\n", total_ops);
	ft_dprintf(2, "[bench] sa: %d | sb: %d | ss: %d\n",
		ps->stats.sa, ps->stats.sb, ps->stats.ss);
	ft_dprintf(2, "[bench] pa: %d | pb: %d\n",
		ps->stats.pa, ps->stats.pb);
	ft_dprintf(2, "[bench] ra: %d | rb: %d | rr: %d\n",
		 ps->stats.ra, ps->stats.rb, ps->stats.rr);
	ft_dprintf(2, "[bench] rra: %d | rrb: %d | rrr: %d\n",
		ps->stats.rra, ps->stats.rrb, ps->stats.rrr);
}

char *get_strategy_name(t_strategy strategy)
{
	if (strategy == SIMPLE)
		return ("Simple");
	else if(strategy == MEDIUM)
		return ("Medium");
	else if(strategy == COMPLEX)
		return ("Complex");
	else if(strategy == ADAPTIVE)
		return ("Adaptive");
	return (NULL);
}
