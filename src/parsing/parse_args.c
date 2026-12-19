/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-kelk <sel-kelk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 11:48:38 by sel-kelk          #+#    #+#             */
/*   Updated: 2026/12/19 11:19:20 by sel-kelk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/push_swap.h"

static int	is_flag(const char *s)
{
	if (!s || s[0] != '-' || s[1] != '-')
		return (0);
	return (1);
}

static int	apply_flag(const char *s, t_ps *ps)
{
	if (!s || !ps)
		return (0);
	if (!ft_strncmp(s, "--simple", 9))
		ps->strategy = "--simple";
	else if (!ft_strncmp(s, "--medium", 9))
		ps->strategy = "--medium";
	else if (!ft_strncmp(s, "--complex", 10))
		ps->strategy = "--complex";
	else if (!ft_strncmp(s, "--adaptive", 11))
		ps->strategy = "--adaptive";
	else if (!ft_strncmp(s, "--bench", 8))
		ps->bench = 1;
	else
		return (0);
	return (1);
}

static int	add_nbr(const char *nbr, t_ps *ps)
{
	int		value;
	t_node	*node;

	if (!nbr || !ps)
		return (0);
	if (!parse_number(nbr, &value))
		return (0);
	node = stack_new_node(value);
	if (!node)
		return (0);
	stack_add_bottom(&ps->a, node);
	return (1);
}

static int	add_arg(char *arg, t_ps *ps)
{
	char	**nbrs;
	int		i;

	if (!arg || !ps)
		return (0);
	nbrs = ft_split(arg, ' ');
	if (!nbrs)
		return (0);
	if (!nbrs[0])
	{
		free_nbrs(nbrs);
		return (0);
	}
	i = 0;
	while (nbrs[i])
	{
		if (!add_nbr(nbrs[i++], ps))
		{
			free_nbrs(nbrs);
			return (0);
		}
	}
	free_nbrs(nbrs);
	return (1);
}

int	parse_args(int argc, char **argv, t_ps *ps)
{
	int	i;

	if (!argv || !ps || argc <= 1)
		return (0);
	i = 1;
	while (i < argc)
	{
		if (is_flag(argv[i]))
		{
			if (!apply_flag(argv[i], ps))
				return (0);
		}
		else
			if (!add_arg(argv[i], ps))
				return (0);
		i++;
	}
	return (1);
}
