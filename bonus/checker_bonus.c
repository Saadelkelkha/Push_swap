/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:12:38 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/02 11:12:38 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./checker_bonus.h"

static int	main_helper(t_ps *ps, t_list *lines)
{
	t_list	*line;

	line = lines;
	while (line)
	{
		if (!is_valid_instruction(line->content))
			return (free_lines(lines), error_cleanup(ps), free(ps), 1);
		line = line->next;
	}
	line = lines;
	while (line)
	{
		if (!exec_instruction(ps, line->content))
			return (free_lines(lines), error_cleanup(ps), free(ps), 1);
		line = line->next;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_ps	*ps;
	t_list	*lines;

	if (argc == 1)
		return (0);
	ps = malloc(sizeof(t_ps));
	if (!ps)
		return (error_cleanup(ps), 1);
	ps_init(ps);
	ps->print_ops = 0;
	lines = NULL;
	if (!parse_args(argc, argv, ps) || !validate_input(&ps->a)
		|| !read_instructions(&lines))
		return (error_cleanup(ps), free(ps), 1);
	if (main_helper(ps, lines))
		return (1);
	if (checker_is_sorted(&ps->a) && ps->b.size == 0)
		return (ft_printf("OK\n"), free_lines(lines), stack_clear(&ps->a)
			, stack_clear(&ps->b), free(ps), 0);
	return (ft_printf("KO\n"), free_lines(lines), stack_clear(&ps->a)
		, stack_clear(&ps->b), free(ps), 0);
}
