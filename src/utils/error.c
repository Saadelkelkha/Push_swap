/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 10:46:42 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/11/29 10:46:42 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

void	print_error(void)
{
	write(2, "Error\n", 6);
}

void	error_cleanup(t_ps *ps)
{
	if (ps)
	{
		stack_clear(&ps->a);
		stack_clear(&ps->b);
	}
	print_error();
}
