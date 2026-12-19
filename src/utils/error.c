/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 10:46:42 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/19 10:29:20 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	free_stacks(t_ps *ps)
{
	if (ps)
	{
		stack_clear(&ps->a);
		stack_clear(&ps->b);
	}
}

void	error_cleanup(t_ps *ps)
{
	free_stacks(ps);
	write(2, "Error\n", 6);
}
