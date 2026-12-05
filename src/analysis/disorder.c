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

	mistake = 0;
	disorder = 0;
	paires = (a->size * (a->size - 1)) / 2;
	while (current->next)
	{
		runner = current->next;
		while (runner)
		{
			if (current->value < runner->value)
				mistake++;
			runner = runner->next;
		}
		current = current->next;
	}
	disorder = paires / mistake;
	return (disorder);
}

int main()
{
	t_stack a;
	t_node *node;

	stack_init(&a);

	node  = stack_new_node(5);
	stack_add_bottom(&a, node);

	node  = stack_new_node(4);
	stack_add_bottom(&a, node);

	node  = stack_new_node(2);
	stack_add_bottom(&a, node);

	node  = stack_new_node(1);
	stack_add_bottom(&a, node);

	printf("disorder : %f", calculate_disorder(&a));



}
