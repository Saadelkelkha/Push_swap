/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:12:38 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/19 10:49:18 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./checker_bonus.h"

static int	exec_instruction(t_ps *ps, const char *line)
{
	if (!ps || !line)
		return (0);
	if (!ft_strncmp("sa\n", line, 4))
		return (op_sa(ps), 1);
	if (!ft_strncmp("sb\n", line, 4))
		return (op_sb(ps), 1);
	if (!ft_strncmp("ss\n", line, 4))
		return (op_ss(ps), 1);
	if (!ft_strncmp("pa\n", line, 4))
		return (op_pa(ps), 1);
	if (!ft_strncmp("pb\n", line, 4))
		return (op_pb(ps), 1);
	if (!ft_strncmp("ra\n", line, 4))
		return (op_ra(ps), 1);
	if (!ft_strncmp("rb\n", line, 4))
		return (op_rb(ps), 1);
	if (!ft_strncmp("rr\n", line, 4))
		return (op_rr(ps), 1);
	if (!ft_strncmp("rra\n", line, 5))
		return (op_rra(ps), 1);
	if (!ft_strncmp("rrb\n", line, 5))
		return (op_rrb(ps), 1);
	if (!ft_strncmp("rrr\n", line, 5))
		return (op_rrr(ps), 1);
	return (0);
}

static int	main_helper(t_ps *ps)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		if (!exec_instruction(ps, line))
			return (error_cleanup(ps), free(line), 1);
		free(line);
		line = get_next_line(0);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_ps	ps;
	int		i;

	if (argc == 1)
		return (0);
	ps_init(&ps);
	ps.print_ops = 0;
	i = 1;
	while (i < argc)
	{
		if (!add_arg(argv[i], &ps))
			return (error_cleanup(&ps), 1);
		i++;
	}
	if (!validate_input(&ps.a))
		return (error_cleanup(&ps), 1);
	if (main_helper(&ps))
		return (1);
	if (is_sorted(&ps.a) && ps.b.size == 0)
		return (ft_dprintf(1, "OK\n"), free_stacks(&ps), 0);
	return (ft_dprintf(1, "KO\n"), free_stacks(&ps), 0);
}
