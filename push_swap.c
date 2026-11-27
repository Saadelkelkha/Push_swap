/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:05:04 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/11/27 10:14:17 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	*ft_reserve_insert_to_stack(int argc, char **argv, int **a, int **b)
{
	int	i;

	*a = malloc(sizeof(int) * (argc - 1));
	if (!(*a))
		return (NULL);
	*b = malloc(sizeof(int) * (argc - 1));
	if (!(*b))
		return (free(*a), NULL);
	i = 1;
	while(i < argc - 1)
		(*a)[i] = argv[i++];
}

int	main(int argc, char **argv)
{
	int	*a;
	int	*b;

	if (argc == 1)
		return (0);
	if(ft_reserve_insert_to_stack(argc, argv, &a, &b))
		return (NULL);
	
}
