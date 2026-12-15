/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoufi <asoufi@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-05 11:55:17 by asoufi            #+#    #+#             */
/*   Updated: 2026-12-05 11:55:17 by asoufi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../../include/push_swap.h"

void	adaptive_sort(t_ps *ps)
{
	double	disorder;

	disorder = calculate_disorder(&ps->a);
	ps->disorder = disorder;
	if (disorder < 0.2)
	{
		ps->strategy = SIMPLE;
		simple_sort(ps);
	}
	else if (disorder < 0.5)
	{
		ps->strategy = MEDIUM;
		medium_sort(ps);
	}
	else
	{
		ps->strategy = COMPLEX;
		complex_sort(ps);
	}
}
