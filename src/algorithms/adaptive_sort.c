/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:55:17 by asoufi            #+#    #+#             */
/*   Updated: 2026/12/19 14:17:32 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	adaptive_sort(t_ps *ps)
{
	double	disorder;

	disorder = calculate_disorder(&ps->a);
	ps->disorder = disorder;
	if (disorder < 0.2)
		simple_sort(ps);
	else if (disorder < 0.5)
	{
		if (ps->a.size <= 5)
			simple_sort(ps);
		else
			medium_sort(ps);
	}
	else
	{
		if (ps->a.size <= 5)
			simple_sort(ps);
		else
			complex_sort(ps);
	}
}
