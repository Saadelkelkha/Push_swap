/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   disorder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoufi <asoufi@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-05 11:51:05 by asoufi            #+#    #+#             */
/*   Updated: 2026-12-05 11:51:05 by asoufi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../../include/push_swap.h"

double calculate_disorder(t_stack *a)
{
	t_node	*current;
	t_node	*runner;
	int		paires;
	int		mistake;
	double	disorder;

	if (!a || a->size < 2)
		return (0.0);
	mistake = 0;
	disorder = 0;
	paires = (a->size * (a->size - 1)) / 2;
	current = a->top;
	while (current)
	{
		runner = current->next;
		while (runner)
		{
			if (current->value > runner->value)
				mistake++;
			runner = runner->next;
		}
		current = current->next;
	}
		disorder = (double)mistake / paires;
	return (disorder);
}
