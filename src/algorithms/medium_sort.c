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
		printf("current_index: %d\n", current->index);
		pos++;
		current = current->next;
	}
	left_pos = pos;
	printf("Left_pos: %d\n", left_pos);
	current = ps.a.bottom;
	pos = ps.a.size - 1;
	while (current && current->index >= nbr_grp)
	{
		printf("current_index: %d\n", current->index);
		pos--;
		current = current->prev;
	}
	printf("Right_pos: %d\n", pos);
	if ((ps.a.size - (pos + 1) + 1) > left_pos)
		pos = left_pos;
	printf("pos: %d\n", pos);
	return (pos);
}

void medium_sort(t_ps *ps)
{
	t_node	*current;
	t_node	*max;
	int		nearest;
	int		rra_to_top;
	int		rrb_to_top;
	int		pos;
	int	nbr_group;
	int		max_pos;
	int		i;
	int		j; //temp
	int		n;

	nbr_group = find_nbr_grp(ps->a.size);
	coordinate_compression(&ps->a);
	j = 0;
	while (ps->a.size > 0)
	{
		i = 0;
		if (j < 10)
			printf("\n|nbr_group = %d, i = %d, size = %d|\n", nbr_group, i, ps->a.size);
		j++;
		if (j == 10)
			break;
		while (i < nbr_group && nbr_group - i <= ps->a.size)
		{
			printf(" stack not empty\n");
			nearest = get_nearset_pos(nbr_group, *ps);
			printf("i : %d\n", i);
			printf("nearest : %d\n", nearest);
			if(nearest > ps->a.size / 2)
			{
				printf("right \n");
				rra_to_top = ps->a.size - nearest;
				while (rra_to_top-- > 0)
					op_rra(ps);
				op_pb(ps);
			}else
			{
				printf("left \n");
				while (nearest-- > 0)
					op_ra(ps);
				op_pb(ps);
			}
			i++;
		}
	}
	current = ps->b.top;
	while (current)
	{
		printf("%d, ", current->value);
		current = current->next;
	}
	current = ps->b.top;
	while (ps->b.size)
	{
		while (current)
		{
			if (current->index > max->index)
			{
				max = current;
				max_pos = pos;
			}
			pos++;
			current = current->next;
		}
		if(max_pos > ps->b.size / 2)
		{
			rrb_to_top = ps->b.size - max_pos;
			while (rrb_to_top-- > 0)
				op_rrb(ps);
			op_pa(ps);
		}else
		{
			while (max_pos-- > 0)
				op_rb(ps);
			op_pa(ps);
		}
		op_pa(ps);
	}
	current = ps->a.top;
	printf("\n");
	while (current)
	{
		printf("%d, ", current->value);
		current = current->next;
	}
}

// int	main()
// {
// 	printf("%d", find_nbr_grp(24));
// 	return (0);
// }

int	main (int argc, char **argv)
{
	t_ps *ps;

	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (1);
	ps_init(ps);
	parse_args(argc, argv, ps);
	medium_sort(ps);
	return (0);
}
