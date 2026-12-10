/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asoufi <asoufi@student.42.fr>              #+#  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026-12-05 11:56:14 by asoufi            #+#    #+#             */
/*   Updated: 2026-12-05 11:56:14 by asoufi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "../../include/push_swap.h"

static int	find_nbr_grp(int size)
{
	int	i;

	i = 1;
	while (i * i != size)
	{
		if (i * i > size)
			return (i);
		i++;
	}
	return (i);
}

static int get_nearset_pos(int nbr_grp, int i, t_ps ps)
{
	int	index;
	int	pos;

	index = 0;
	while (current)
	{
		if (current->index < min->index)
		{
			min = current;
			nearrest = pos;
		}
		pos++;
		current = current->next;
	}
	while ()
}

void medium_sort(t_ps *ps)
{
	t_node	*current;
	t_node	*min;
	int		nearrest;
	int		size;
	int		pos;
	float	nbr_group;
	int		min_pos;
	int		i;
	int n;

	nbr_group = find_nbr_grp(ps->a.size);
	i = 0;
	coordinate_compression(&ps->a);
	while (ps->a.size > 0)
	{
		while (i < nbr_group && i < ps->a.size)
		{
			while (current)
			{
				if (current->index < min->index)
				{
					min = current;
					nearrest = pos;
				}
				pos++;
				current = current->next;
			}
			while (current)
			{
				if (current->index < ps->a.size / 2)
				{
					nearrest = pos;
				}else if (current->index >= ps->a.size)
				{

				}
				pos++;
				current = current->next;
			}
			i++;
		}
		nbr_group += n;
		current = ps->a.top;
		min = current;
		min_pos = 0;
		pos = 0;
		if(min_pos > ps->a.size / 2)
		{
			size = ps->a.size - min_pos;
			while (size-- > 0)
				op_rra(ps);
			op_pb(ps);
		}else
		{
			while (min_pos-- > 0)
				op_ra(ps);
			op_pb(ps);
		}
		op_pb(ps);
	}
	while (ps->b.size > 0)
		op_pa(ps);
}

// int	main()
// {
// 	printf("%d", find_nbr_grp(24));
// 	return (0);
// }
