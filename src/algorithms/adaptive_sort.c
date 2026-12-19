/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:55:17 by asoufi            #+#    #+#             */
/*   Updated: 2026/12/19 11:33:29 by sel-kelk         ###   ########.fr       */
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
		ps->strategy = "--simple";
		simple_sort(ps);
	}
	else if (disorder < 0.5)
	{
		ps->strategy = "--medium";
		medium_sort(ps);
	}
	else
	{
		ps->strategy = "--complex";
		complex_sort(ps);
	}
}
