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

static int get_nearset_pos(int nbr_grp, t_ps ps)
{
	int		pos;
	t_node	*current;
	int		left_pos;

	current = ps.a.top;
	pos = 0;
	while (current && current->index >= nbr_grp)
	{
		pos++;
		current = current->next;
	}
	left_pos = pos;
	current = ps.a.bottom;
	pos = ps.a.size - 1;
	while (current && current->index >= nbr_grp)
	{
		pos--;
		current = current->prev;
	}
	if ((ps.a.size - (pos + 1) + 1) > left_pos)
		pos = left_pos;
	return (pos);
}

static void	push_groups_to_b(t_ps *ps, int nbr_group)
{
	int	i;
	int	nearest;
	int	rra_to_top;

	i = 0;
	while (ps->a.size > 0)
	{
		i = 0;
		while (i < nbr_group && nbr_group - i <= ps->a.size)
		{
			nearest = get_nearset_pos(nbr_group, *ps);
			rra_to_top = ps->a.size - nearest;
			if(nearest > ps->a.size / 2)
				while (rra_to_top-- > 0)
					op_rra(ps);
			else
				while (nearest-- > 0)
					op_ra(ps);
			op_pb(ps);
			i++;
		}
	}
}

static void	push_all_to_a(t_ps *ps, int nbr_group)
{
	t_node	*current;
	t_node	*max;
	int		rrb_to_top;
	int		pos;
	int		max_pos;

	while (ps->b.size)
	{
		max_pos = found_max_or_min(ps->b, 1);
		rrb_to_top = ps->b.size - max_pos;
		if(max_pos > ps->b.size / 2)
			while (rrb_to_top-- > 0)
				op_rrb(ps);
		else
			while (max_pos-- > 0)
				op_rb(ps);
		op_pa(ps);
	}
}

void medium_sort(t_ps *ps)
{
	t_node	*current;
	int		rrb_to_top;
	int		pos;
	int		nbr_group;
	int		max_pos;

	nbr_group = find_nbr_grp(ps->a.size);
	coordinate_compression(&ps->a);
	push_groups_to_b(ps, nbr_group);
	push_all_to_a(ps, nbr_group);
}

int	main (int argc, char **argv)
{
	t_ps *ps;
	t_node *current;

	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (1);
	ps_init(ps);
	parse_args(argc, argv, ps);
	medium_sort(ps);

		current = ps->a.top;
		printf("###############STACK A\n");
		while (current)
		{
			printf("%d, ", current->value);
			current = current->next;
		}
		printf("\n");
	return (0);
}
