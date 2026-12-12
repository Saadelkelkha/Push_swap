/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coordinate_compression.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:53:53 by asoufi            #+#    #+#             */
/*   Updated: 2026/12/12 13:25:33 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void coordinate_compression(t_stack *a)
{
	t_node	*current;
	t_node	*runner;
	int		count;

	if (!a)
		return ;
	count = 0;
	current = a->top;
	while (current)
	{
		runner = a->top;
		count = 0;
		while (runner)
		{
			if (current->value > runner->value)
				count++;
			runner = runner->next;
		}
		current->index = count;
		current = current->next;
	}
}
